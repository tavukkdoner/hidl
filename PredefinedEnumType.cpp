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

#include "PredefinedEnumType.h"

#include <hidl-util/Formatter.h>
#include <android-base/logging.h>

namespace android {

PredefinedEnumType::PredefinedEnumType(const char *name, ScalarType::Kind kind)
    :mName(name), mStorageType(new ScalarType(kind)) {}

std::string PredefinedEnumType::getCppType(StorageMode, std::string *extra,
                                           bool) const {
    extra->clear();
    return mName;
}

void PredefinedEnumType::addNamedTypesToSet(std::set<const FQName> &) const {
    // do nothing
}

std::string PredefinedEnumType::getJavaType() const {
    CHECK(mStorageType != NULL);
    return mStorageType->getJavaType();
}

void PredefinedEnumType::emitReaderWriter(
        Formatter &out,
        const std::string &name,
        const std::string &parcelObj,
        bool parcelObjIsPointer,
        bool isReader,
        ErrorMode mode) const {
    CHECK(mStorageType != NULL);
    mStorageType->emitReaderWriterWithCast(
            out,
            name,
            parcelObj,
            parcelObjIsPointer,
            isReader,
            mode,
            true /* needsCast */);
}

bool PredefinedEnumType::isJavaCompatible() const {
    return false;
}

bool PredefinedEnumType::needsEmbeddedReadWrite() const { return false; }

bool PredefinedEnumType::resultNeedsDeref() const {
    return false;
}

PredefinedEnumType::~PredefinedEnumType() { delete mStorageType; }

}  // namespace android

