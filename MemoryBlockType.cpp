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

#include "MemoryBlockType.h"

#include "HidlTypeAssertion.h"

#include <android-base/logging.h>
#include <hidl-util/Formatter.h>

namespace android {

using std::string;

MemoryBlockType::MemoryBlockType(Scope* parent) : MemoryType(parent) {}

std::string MemoryBlockType::getCppType(StorageMode mode, bool specifyNamespaces) const {
    const std::string base =
        std::string(specifyNamespaces ? "::android::hardware::" : "") + "hidl_memory_block";
    switch (mode) {
        case StorageMode_Stack:
            return base;
        case StorageMode_Argument:
            return "const " + base + "&";
        case StorageMode_Result:
            return "const " + base + "*";
    }
    return base;
}

std::string MemoryBlockType::getCppResultType(bool specifyNamespaces) const {
    return getCppType(StorageMode_Stack, specifyNamespaces);
}

bool MemoryBlockType::resultNeedsDeref() const {
    return false;
}

std::string MemoryBlockType::typeName() const {
    return "memory_block";
}

bool MemoryBlockType::needsEmbeddedReadWrite() const {
    return false;
}

void MemoryBlockType::emitReaderWriter(Formatter& out, const std::string& name,
                                       const std::string& parcelObj, bool parcelObjIsPointer,
                                       bool isReader, ErrorMode mode) const {
    const std::string parcelObjDeref = parcelObj + (parcelObjIsPointer ? "->" : ".");

    if (!isReader) {
        out << "if ( " << name << ".mToken == nullptr ) { \n";
        out << "    _hidl_err = " << parcelObjDeref << "writeStrongBinder(nullptr);\n";
        out << "} else { \n";
        out << "    ::android::sp<::android::hardware::IBinder> _hidl_binder = \n";
        out << "        ::android::hardware::toBinder<::android::hidl::memory::V1_0::IMemoryToken>("
            << name << ".mToken);\n";
        out << "    if (_hidl_binder.get() != nullptr) {\n";
        out << "        _hidl_err = " << parcelObjDeref << "writeStrongBinder(_hidl_binder);\n";
        out << "    } else {\n";
        out << "        _hidl_err = ::android::UNKNOWN_ERROR;\n";
        out << "    }\n";
        out << "}\n";
        handleError(out, mode);
        out << "_hidl_err = " << parcelObjDeref << "writeUint64(" << name << ".mSize);\n";
        handleError(out, mode);
        out << "_hidl_err = " << parcelObjDeref << "writeUint64(" << name << ".mOffset);\n";
        handleError(out, mode);
        out << "::android::hardware::ProcessState::self()->startThreadPool();\n";
    } else {
        out << "{\n";
        out << "::android::sp<::android::hardware::IBinder> tokenBinder;\n";
        out << "_hidl_err = " << parcelObjDeref << "readNullableStrongBinder(&tokenBinder);\n";
        handleError(out, mode);
        out << name
            << ".mToken = "
               "::android::hardware::fromBinder<::android::hidl::memory::V1_0::IMemoryToken,::"
               "android::hidl::memory::V1_0::BpHwMemoryToken,::android::hidl::memory::V1_0::"
               "BnHwMemoryToken>(tokenBinder);\n";
        out << "_hidl_err = " << parcelObjDeref << "readUint64(&" << name << ".mSize);\n";
        handleError(out, mode);
        out << "_hidl_err = " << parcelObjDeref << "readUint64(&" << name << ".mOffset);\n";

        handleError(out, mode);
        out << "}\n";
    }
}

}  // namespace android
