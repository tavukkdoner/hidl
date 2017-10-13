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

#include "MemBlkType.h"

#include "HidlTypeAssertion.h"

#include <android-base/logging.h>
#include <hidl-util/Formatter.h>

namespace android {

using std::string;

MemBlkType::MemBlkType(Scope* parent) : MemoryType(parent) {}

string MemBlkType::getCppType(StorageMode mode, bool specifyNamespaces) const {
    const string from = "hidl_memory", to = "hidl_memblk";
    string s = MemoryType::getCppType(mode, specifyNamespaces);
    size_t pos = s.find(from);
    if (pos != std::string::npos) s = s.replace(pos, from.length(), to);
    return s;
}

std::string MemBlkType::typeName() const {
    return "memblk";
}

std::string MemBlkType::getVtsType() const {
    return "TYPE_HIDL_MEMBLK";
}

void MemBlkType::emitReaderWriterEmbedded(Formatter& out, size_t /* depth */,
                                          const std::string& name,
                                          const std::string& /*sanitizedName*/, bool nameIsPointer,
                                          const std::string& parcelObj, bool parcelObjIsPointer,
                                          bool isReader, ErrorMode mode,
                                          const std::string& parentName,
                                          const std::string& offsetText) const {
    emitReaderWriterEmbeddedForTypeName(
        out, nameIsPointer ? ("&(" + name + "->mType)") : name + ".mType", nameIsPointer, parcelObj,
        parcelObjIsPointer, isReader, mode, parentName,
        offsetText + "+offsetof(::android::hardware::hidl_memblk, mType)",
        "::android::hardware::hidl_string", "" /* childName */, "::android::hardware");
}

}  // namespace android
