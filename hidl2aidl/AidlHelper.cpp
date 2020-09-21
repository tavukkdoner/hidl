/*
 * Copyright (C) 2019 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <android-base/logging.h>
#include <android-base/strings.h>
#include <hidl-util/FQName.h>
#include <hidl-util/Formatter.h>
#include <hidl-util/StringHelper.h>
#include <set>
#include <string>
#include <vector>

#include "AidlHelper.h"
#include "ArrayType.h"
#include "CompoundType.h"
#include "Coordinator.h"
#include "Interface.h"
#include "Method.h"
#include "NamedType.h"
#include "Reference.h"
#include "Scope.h"

namespace android {

Formatter* AidlHelper::notesFormatter = nullptr;
Formatter* AidlHelper::translateHeaderFormatter = nullptr;
Formatter* AidlHelper::translateSourceFormatter = nullptr;

Formatter& AidlHelper::notes() {
    CHECK(notesFormatter != nullptr);
    return *notesFormatter;
}

void AidlHelper::setNotes(Formatter* formatter) {
    CHECK(formatter != nullptr);
    notesFormatter = formatter;
}

Formatter& AidlHelper::translatorHeader() {
    CHECK(translateHeaderFormatter != nullptr);
    return *translateHeaderFormatter;
}

Formatter& AidlHelper::translatorSource() {
    CHECK(translateSourceFormatter != nullptr);
    return *translateSourceFormatter;
}

void AidlHelper::setTranslateSource(Formatter* formatter) {
    CHECK(formatter != nullptr);
    translateSourceFormatter = formatter;
}

void AidlHelper::setTranslateHeader(Formatter* formatter) {
    CHECK(formatter != nullptr);
    translateHeaderFormatter = formatter;
}

const std::string namedTypeTranslation(const std::set<const NamedType*>& namedTypes,
                                       const NamedType* type, const FieldWithVersion& field) {
    if (namedTypes.find(type) == namedTypes.end()) {
        return "Unknown type: " + type->fqName().string() + "\n";
    } else {
        return "out." + field.field->name() + " = translate" +
               AidlHelper::getAidlType(*type, type->fqName()) + "(in." + field.fullName + ");\n";
    }
}

const std::string fieldTranslation(const std::set<const NamedType*>& namedTypes,
                                   const FieldWithVersion& field) {
    // TODO(b/158489355) Need to support and validate more types like arrays/vectors.
    std::stringstream translation;
    if (field.field->type().isNamedType()) {
        translation << namedTypeTranslation(
                namedTypes, static_cast<const NamedType*>(field.field->get()), field);
    } else {
        translation << "out." << field.field->name() << " = in." << field.fullName << ";\n";
    }
    return translation.str();
}

const std::string declareAidlOutVariable(const NamedType* type) {
    return "aidl::" +
           base::Join(base::Split(AidlHelper::getAidlPackage(type->fqName()), "."), "::") +
           "::" + AidlHelper::getAidlType(*type, type->fqName()) + " out;\n";
}

const std::string declareAidlFunctionSignature(const NamedType* type) {
    return "aidl::" +
           base::Join(base::Split(AidlHelper::getAidlPackage(type->fqName()), "."), "::") +
           "::" + AidlHelper::getAidlType(*type, type->fqName()) + " translate" +
           AidlHelper::getAidlType(*type, type->fqName()) + "(const " + type->fullName() + "& in)";
}

const std::string ndkGetPackageFilePath(const NamedType* type) {
    std::vector<std::string> res{};
    std::istringstream ss(type->fqName().package());
    std::string s;
    while (std::getline(ss, s, '.')) {
        if (!s.empty()) res.push_back(s);
    }
    return base::Join(res, "/");
}

const std::string ndkHidlIncludeFile(const NamedType* type) {
    std::stringstream include;
    if (type->parent()->isInterface()) {
        include << "#include \"" << ndkGetPackageFilePath(type) << "/" << type->fqName().version()
                << "/" << type->parent()->fqName().getInterfaceName() << ".h\"\n";
    } else {
        include << "#include \"" << ndkGetPackageFilePath(type) << "/" << type->fqName().version()
                << "/types.h\"\n";
    }
    return include.str();
}

const std::string ndkAidlIncludeFile(const NamedType* type) {
    std::stringstream include;
    // AIDL header files
    include << "#include \"aidl/" << ndkGetPackageFilePath(type) << "/"
            << AidlHelper::getAidlType(*type, type->fqName()) << ".h\"\n";

    return include.str();
}

void emitNdkTranslateHeader(
        const std::set<const NamedType*>& namedTypes,
        const std::map<const NamedType*, const ProcessedCompoundType>& processedTypes) {
    std::set<std::string> includes;
    std::stringstream source;

    for (const auto& type : namedTypes) {
        const auto& it = processedTypes.find(type);
        if (it == processedTypes.end()) {
            CHECK(type->isInterface() || type->isEnum())
                    << "Unexpected type: " << type->fqName().string();
            continue;
        }
        includes.insert(ndkAidlIncludeFile(type));
        includes.insert(ndkHidlIncludeFile(type));
        source << declareAidlFunctionSignature(type) << ";\n";
    }
    AidlHelper::translatorHeader() << "#pragma once\n\n";
    AidlHelper::translatorHeader() << base::Join(includes, "") << "\n";
    AidlHelper::translatorHeader() << source.str();
}

void emitNdkTranslateSource(
        const std::set<const NamedType*>& namedTypes,
        const std::map<const NamedType*, const ProcessedCompoundType>& processedTypes) {
    AidlHelper::translatorSource() << "#include \"translate.h\"\n\n";

    for (const auto& type : namedTypes) {
        const auto& it = processedTypes.find(type);
        if (it == processedTypes.end()) {
            continue;
        }
        AidlHelper::translatorSource() << declareAidlFunctionSignature(type) << " {\n";
        AidlHelper::translatorSource().indent();

        AidlHelper::translatorSource() << declareAidlOutVariable(type);

        const ProcessedCompoundType& processedType = it->second;
        for (const auto& field : processedType.fields) {
            AidlHelper::translatorSource() << fieldTranslation(namedTypes, field);
        }

        AidlHelper::translatorSource() << "return out;\n";
        AidlHelper::translatorSource().unindent();
        AidlHelper::translatorSource() << "}\n\n";
    }
}

void AidlHelper::emitTranslation(
        const std::set<const NamedType*>& namedTypes,
        const std::map<const NamedType*, const ProcessedCompoundType>& processedTypes) {
    // TODO(b/158489355) Need to support Java and cpp as well
    emitNdkTranslateHeader(namedTypes, processedTypes);
    emitNdkTranslateSource(namedTypes, processedTypes);
}

std::string AidlHelper::getAidlName(const FQName& fqName) {
    std::vector<std::string> names;
    for (const std::string& name : fqName.names()) {
        names.push_back(StringHelper::Capitalize(name));
    }
    return StringHelper::JoinStrings(names, "");
}

std::string AidlHelper::getAidlPackage(const FQName& fqName) {
    std::string aidlPackage = fqName.package();
    if (fqName.getPackageMajorVersion() != 1) {
        aidlPackage += std::to_string(fqName.getPackageMajorVersion());
    }

    return aidlPackage;
}

std::string AidlHelper::getAidlFQName(const FQName& fqName) {
    return getAidlPackage(fqName) + "." + getAidlName(fqName);
}

void AidlHelper::importLocallyReferencedType(const Type& type, std::set<std::string>* imports) {
    if (type.isArray()) {
        return importLocallyReferencedType(*static_cast<const ArrayType*>(&type)->getElementType(),
                                           imports);
    }
    if (type.isTemplatedType()) {
        return importLocallyReferencedType(
                *static_cast<const TemplatedType*>(&type)->getElementType(), imports);
    }

    if (!type.isNamedType()) return;
    const NamedType& namedType = *static_cast<const NamedType*>(&type);

    std::string import = AidlHelper::getAidlFQName(namedType.fqName());
    imports->insert(import);
}

// This tries iterating over the HIDL AST which is a bit messy because
// it has to encode the logic in the rest of hidl2aidl. It would be better
// if we could iterate over the AIDL structure which has already been
// processed.
void AidlHelper::emitFileHeader(
        Formatter& out, const NamedType& type,
        const std::map<const NamedType*, const ProcessedCompoundType>& processedTypes) {
    out << "// FIXME: license file if you have one\n\n";
    out << "package " << getAidlPackage(type.fqName()) << ";\n\n";

    std::set<std::string> imports;

    // Import all the defined types since they will now be in a different file
    if (type.isScope()) {
        const Scope& scope = static_cast<const Scope&>(type);
        for (const NamedType* namedType : scope.getSubTypes()) {
            importLocallyReferencedType(*namedType, &imports);
        }
    }

    // Import all the referenced types
    if (type.isInterface()) {
        // This is a separate case because getReferences doesn't traverse all the superTypes and
        // sometimes includes references to types that would not exist on AIDL
        const std::vector<const Method*>& methods =
                getUserDefinedMethods(static_cast<const Interface&>(type));
        for (const Method* method : methods) {
            for (const Reference<Type>* ref : method->getReferences()) {
                importLocallyReferencedType(*ref->get(), &imports);
            }
        }
    } else if (type.isCompoundType()) {
        // Get all of the imports for the flattened compound type that may
        // include additional fields and subtypes from older versions
        const auto& it = processedTypes.find(&type);
        CHECK(it != processedTypes.end()) << "Failed to find " << type.fullName();
        const ProcessedCompoundType& processedType = it->second;

        for (const auto& field : processedType.fields) {
            importLocallyReferencedType(*field.field->get(), &imports);
        }
        for (const auto& subType : processedType.subTypes) {
            importLocallyReferencedType(*subType, &imports);
        }
    } else {
        for (const Reference<Type>* ref : type.getReferences()) {
            if (ref->get()->definedName() == type.fqName().name()) {
                // Don't import the referenced type if this is referencing itself
                continue;
            }
            importLocallyReferencedType(*ref->get(), &imports);
        }
    }

    for (const std::string& import : imports) {
        out << "import " << import << ";\n";
    }

    if (imports.size() > 0) {
        out << "\n";
    }
}

Formatter AidlHelper::getFileWithHeader(
        const NamedType& namedType, const Coordinator& coordinator,
        const std::map<const NamedType*, const ProcessedCompoundType>& processedTypes) {
    std::string aidlPackage = getAidlPackage(namedType.fqName());
    Formatter out = coordinator.getFormatter(namedType.fqName(), Coordinator::Location::DIRECT,
                                             base::Join(base::Split(aidlPackage, "."), "/") + "/" +
                                                     getAidlName(namedType.fqName()) + ".aidl");
    emitFileHeader(out, namedType, processedTypes);
    return out;
}

void AidlHelper::processCompoundType(const CompoundType& compoundType,
                                     ProcessedCompoundType* processedType,
                                     const std::string& prefix) {
    // Gather all of the subtypes defined in this type
    for (const NamedType* subType : compoundType.getSubTypes()) {
        processedType->subTypes.insert(subType);
    }
    std::pair<size_t, size_t> version = compoundType.fqName().hasVersion()
                                                ? compoundType.fqName().getVersion()
                                                : std::pair<size_t, size_t>{0, 0};
    for (const NamedReference<Type>* field : compoundType.getFields()) {
        // Check for references to an older version of itself
        if (field->get()->typeName() == compoundType.typeName()) {
            processCompoundType(static_cast<const CompoundType&>(*field->get()), processedType,
                                prefix + field->name() + ".");
        } else {
            // Handle duplicate field names. Keep only the most recent definitions.
            auto it = std::find_if(processedType->fields.begin(), processedType->fields.end(),
                                   [field](auto& processedField) {
                                       return processedField.field->name() == field->name();
                                   });
            if (it != processedType->fields.end()) {
                AidlHelper::notes()
                        << "Found conflicting field name \"" << field->name()
                        << "\" in different versions of " << compoundType.fqName().name() << ". ";

                if (version.first > it->version.first ||
                    (version.first == it->version.first && version.second > it->version.second)) {
                    AidlHelper::notes()
                            << "Keeping " << field->get()->typeName() << " from " << version.first
                            << "." << version.second << " and discarding "
                            << (it->field)->get()->typeName() << " from " << it->version.first
                            << "." << it->version.second << ".\n";
                    it->fullName = prefix + field->name();
                    it->field = field;
                    it->version = version;
                } else {
                    AidlHelper::notes()
                            << "Keeping " << (it->field)->get()->typeName() << " from "
                            << it->version.first << "." << it->version.second << " and discarding "
                            << field->get()->typeName() << " from " << version.first << "."
                            << version.second << ".\n";
                }
            } else {
                processedType->fields.push_back({field, prefix + field->name(), version});
            }
        }
    }
}

}  // namespace android
