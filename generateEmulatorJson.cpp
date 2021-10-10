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

#include "AST.h"
#include "EnumType.h"

#include <json/json.h>

namespace android {

void AST::emitMetadataTypeDeclarations(Formatter& out) const {
    Json::Value root(Json::arrayValue);
    for (const auto& type : mRootScope.getSubTypes()) {
        if (!type->isEnum()) {
            continue;
        }
        auto enumType = dynamic_cast<const EnumType *>(type);
        Json::Value enumTypeJson;
        const ScalarType *scalarType = enumType->storageType()->resolveToScalarType();
        enumTypeJson["name"] = enumType->definedName();

        if (enumType->getDocComment() != nullptr) {
            auto lines = enumType->getDocComment()->lines();
            std::ostringstream description;
            for (const auto &line : lines) {
                description << line << std::endl;
            }
            enumTypeJson["description"] = description.str(); 
        }

        Json::Value values(Json::arrayValue);
        for (const auto &entry : enumType->values()) {
            Json::Value jsonValue;       
            jsonValue["name"] = entry->name();
            if (entry->getDocComment() != nullptr) {
                auto lines = entry->getDocComment()->lines();
                std::ostringstream description;
                bool firstLine = true;
                for (const auto &line : lines) {
                    if (!line.empty()) {
                        if (line.at(0) != '@') {
                            if (firstLine) {
                                jsonValue["shortDesc"] = line;
                                firstLine = false;
                            }
                            description << line << std::endl;
                        } else if (line.length() >= 11 && line.compare(1, 9, "data_enum") == 0) {
                            jsonValue["data_enum"] = line.substr(11);
                        }
                    }
                }
                std::string descstr = description.str();
                jsonValue["description"] = descstr.substr(0, descstr.size() - 1);
            }
            std::string value = entry->rawValue(scalarType->getKind());
            CHECK(!value.empty());
            jsonValue["value"] = stoi(value);
            values.append(jsonValue);
        }
        enumTypeJson["values"] = values;
        root.append(enumTypeJson);
    }
    Json::StreamWriterBuilder factory;
    std::unique_ptr<Json::StreamWriter> const writer(factory.newStreamWriter());
    std::ostringstream ss;
    writer->write(root, &ss);
    out << ss.str();
}

void AST::generateTypesMetadata(Formatter& out) const {
    if (!isInterface()) {
        emitMetadataTypeDeclarations(out);
    }
}

}  // namespace android
