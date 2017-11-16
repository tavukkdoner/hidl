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

#include "Coordinator.h"
#include "EnumType.h"
#include "HidlTypeAssertion.h"
#include "Interface.h"
#include "Method.h"
#include "Reference.h"
#include "ScalarType.h"
#include "Scope.h"

#include <android-base/logging.h>
#include <hidl-util/Formatter.h>
#include <hidl-util/StringHelper.h>
#include <algorithm>
#include <string>
#include <vector>

namespace android {

status_t AST::generateCppSourcesBuiltinTypes(Formatter& out) const {
    if (mPackage.string() == "android.hidl.memory.token@1.0") {
        out << "namespace android {\n";
        out << "namespace hardware {\n";
        out << "using ::android::hidl::memory::token::V1_0::IMemoryToken;\n";
        out << "hidl_memory_block::hidl_memory_block() : mSize(0), mOffset(0) {}\n";
        out << "hidl_memory_block::hidl_memory_block(sp<IMemoryToken> token, uint64_t size, "
               "uint64_t offset)\n";
        out << "    : mToken(token), mSize(size), mOffset(offset) {}\n";
        out << "sp<IMemoryToken> hidl_memory_block::token() const {\n";
        out << "    return mToken;\n";
        out << "}\n";
        out << "void hidl_memory_block::setTo(sp<IMemoryToken> token, uint64_t size, uint64_t "
               "offset) {\n";
        out << "    mToken = token;\n";
        out << "    mSize = size;\n";
        out << "   mOffset = offset;\n";
        out << "}\n";
        out << "}  // namespace hardware\n";
        out << "}  // namespace android\n";
    }
    return OK;
}

}  // namespace android
