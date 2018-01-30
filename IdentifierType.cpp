/*
 * Copyright (C) 2016 The Android Open Source Project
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

#include "IdentifierType.h"

#include <hidl-util/Formatter.h>

#include "ScalarType.h"

namespace android {

IdentifierType::IdentifierType(Scope* parent) : TemplatedType(parent) {}

std::string IdentifierType::templatedTypeName() const {
    return "type_identifier";
}

bool IdentifierType::isCompatibleElementType(const Type* /* elementType */) const {
    return true;
}

std::string IdentifierType::getCppType(StorageMode mode,
                                 bool specifyNamespaces) const {
    const std::string base =
          std::string(specifyNamespaces ? "::android::hardware::" : "")
        + "hidl_identifier<"
        + mElementType->getCppStackType( specifyNamespaces)
        + ">";

    switch (mode) {
        case StorageMode_Argument:
            return "const " + base + "&";
        default:
            return base;
    }
}

std::string IdentifierType::getVtsType() const {
    return "TYPE_IDENTIFIER";
}

bool IdentifierType::isElidableType() const {
    return true;
}

bool IdentifierType::deepCanCheckEquality(std::unordered_set<const Type*>* /* visited */) const {
    return true;
}

void IdentifierType::getAlignmentAndSize(size_t *align, size_t *size) const {
    // no implementation of scalar type because this should never be converted to one
    return ScalarType(ScalarType::KIND_UINT64, nullptr).getAlignmentAndSize(align, size);
}

void IdentifierType::emitReaderWriter(
        Formatter &out,
        const std::string &name,
        const std::string &parcelObj,
        bool parcelObjIsPointer,
        bool isReader,
        ErrorMode mode) const {
    // no implementation of scalar type because this should never be converted to one
    ScalarType(ScalarType::KIND_UINT64, nullptr).emitReaderWriterWithCast(
            out,
            // FIXME: just for quick testing, will convert to a proper method in libhidl
            std::string() + "*reinterpret_cast<" + (isReader ? "" : "const ") + "uint64_t*>(&" + name + ")",
            parcelObj,
            parcelObjIsPointer,
            isReader,
            mode,
            true /* needsCast */);
}

// a bitfield maps to the underlying scalar type in C++, so operator<< is
// already defined. We can still emit useful information if the bitfield is
// in a struct / union by overriding emitDump as below.
void IdentifierType::emitDump(
        Formatter &out,
        const std::string &streamName,
        const std::string & /* name */) const {
    out << streamName << " += \"(identifier)\""; // completely opaque
}

void IdentifierType::emitJavaDump(
        Formatter &out,
        const std::string &streamName,
        const std::string & /* name */) const {
    out << streamName << ".append(\"(identifier)\");\n";
}

}  // namespace android

