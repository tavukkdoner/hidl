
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

#include <hidl-util/Formatter.h>
#include <string>

#include "AidlType.h"
#include "NamedType.h"
#include "Type.h"
#include "VectorType.h"

namespace android {

AidlType::AidlType(const Type& type) : mType(type){};

std::string AidlType::getAidlType() const {
    if (mType.isVector()) {
        const VectorType& vec = static_cast<const VectorType&>(mType);
        const Type* elementType = vec.getElementType();

        // Aidl doesn't support List<*> for C++ and NDK backends
        return AidlType(*elementType).getAidlType() + "[]";
    } else {
        return mType.getJavaType();
    }
}

NamedAidlType::NamedAidlType(const NamedType& namedType) : mNamedType(namedType) {}

void NamedAidlType::emitAidlDefinition(Formatter& out) const {
    if (mNamedType.isTypeDef()) {
        // TODO: emit some warning
    } else if (mNamedType.isCompoundType()) {
        // TODO: emit parcelables
    } else if (mNamedType.isEnum()) {
        // TODO: emit some warning
    } else {
        // TODO: what is this??
    }
    out << "parcelable " << mNamedType.definedName() << " {}\n";
}

}  // namespace android