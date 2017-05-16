/*
 * Copyright (C) 2017 The Android Open Source Project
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

#include <android-base/logging.h>
#include <hidl-util/Formatter.h>

#include "Coordinator.h"
#include "Interface.h"
#include "NamedType.h"

namespace android {

status_t AST::generateExtendedHal(const std::string& outputPath) const {
    const Interface* iface = getInterface();
    std::string ifaceName = iface ? iface->localName() : "types";
    std::string path = outputPath + ifaceName + ".hal";

    CHECK(Coordinator::MakeParentHierarchy(path));
    FILE* file = fopen(path.c_str(), "w");
    if (file == NULL) {
        return -errno;
    }

    Formatter out(file);

    out << "package " << package().upRev().string() << ";\n\n";

    status_t err;
    for (const auto& pair : mDefinedTypesByFullName) {
        if ((err = pair.second->emitExtendedHalImports(out)) != OK) {
            return err;
        }
    }
    out << "\n";
    for (const auto& pair : mDefinedTypesByFullName) {
        if ((err = pair.second->emitExtendedHal(out)) != OK) {
            return err;
        }
        out << "\n";
    }
    return OK;
}

}  // namespace android
