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
        case StorageMode_Result:
            return base;
        case StorageMode_Argument:
            return "const " + base + "&";
    }
    return base;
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
        out.sIf(name + ".token() == nullptr",
                [&] { out << "_hidl_err = " << parcelObjDeref << "writeStrongBinder(nullptr);\n"; })
            .sElse([&] {
                out << "using ::android::hidl::memory::V1_1::IMemoryToken;\n";
                out << "sp<IBinder> _hidl_binder = toBinder<IMemoryToken>(" << name
                    << ".token());\n";
                out.sIf("_hidl_binder.get() != nullptr",
                        [&] {
                            out << "_hidl_err = " << parcelObjDeref
                                << "writeStrongBinder(_hidl_binder);\n";
                        })
                    .sElse([&] { out << "_hidl_err = UNKNOWN_ERROR;\n"; })
                    .endl();
            })
            .endl();
        handleError(out, mode);
        out << "_hidl_err = " << parcelObjDeref << "writeUint64(" << name << ".size());\n";
        handleError(out, mode);
        out << "_hidl_err = " << parcelObjDeref << "writeUint64(" << name << ".offset());\n";
        handleError(out, mode);
        out << "ProcessState::self()->startThreadPool();\n";
    } else {
        out.block([&] {
               out << "sp<IBinder> tokenBinder;\n";
               out << "uint64_t buf;\n";
               out << "_hidl_err = " << parcelObjDeref
                   << "readNullableStrongBinder(&tokenBinder);\n";
               handleError(out, mode);
               out << "auto token = fromBinder<\n";
               out.indent(4, [&] {
                   out << "::android::hidl::memory::V1_1::IMemoryToken,\n";
                   out << "::android::hidl::memory::V1_1::BpHwMemoryToken,\n";
                   out << "::android::hidl::memory::V1_1::BnHwMemoryToken>(tokenBinder);\n";
               });
               out << name << ".setToken(token);\n";
               out << "_hidl_err = " << parcelObjDeref << "readUint64(&buf);\n";
               out << name << ".setSize(buf);\n";
               handleError(out, mode);
               out << "_hidl_err = " << parcelObjDeref << "readUint64(&buf);\n";
               out << name << ".setOffset(buf);\n";
               handleError(out, mode);
           })
            .endl();
    }
}

}  // namespace android
