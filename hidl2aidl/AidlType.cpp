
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
#include "CompoundType.h"
#include "EnumType.h"
#include "NamedType.h"
#include "Reference.h"
#include "Type.h"
#include "TypeDef.h"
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

static void emitTypeDefAidlDefinition(Formatter& out, const TypeDef& typeDef) {
    out << "// Cannot convert typedef " << typeDef.fqName().string()
        << " since AIDL does not support typedefs.\n";
}

static void emitEnumAidlDefinition(Formatter& out, const EnumType& enumType) {
    out << "// Cannot convert enum " << enumType.fqName().string()
        << " since AIDL does not support enums.\n";
}

static void emitCompoundTypeAidlDefinition(Formatter& out, const CompoundType& compoundType) {
    for (const NamedType* namedType : compoundType.getSubTypes()) {
        NamedAidlType(*namedType).emitAidlDefinition(out);
    }

    compoundType.emitDocComment(out);
    out << "parcelable " << compoundType.definedName() << " ";
    out.block([&] {
        for (const NamedReference<Type>* field : compoundType.getFields()) {
            field->emitDocComment(out);
            // TODO: nested types now should not be referenced as nested types. instead they should
            // be refered to by their direct name.
            out << AidlType(*field->get()).getAidlType() << " " << field->name() << ";\n";
        }
    });
    out << "\n\n";
}

void NamedAidlType::emitAidlDefinition(Formatter& out) const {
    if (mNamedType.isTypeDef()) {
        const TypeDef& typeDef = static_cast<const TypeDef&>(mNamedType);
        emitTypeDefAidlDefinition(out, typeDef);
    } else if (mNamedType.isCompoundType()) {
        const CompoundType& compoundType = static_cast<const CompoundType&>(mNamedType);
        emitCompoundTypeAidlDefinition(out, compoundType);
    } else if (mNamedType.isEnum()) {
        const EnumType& enumType = static_cast<const EnumType&>(mNamedType);
        emitEnumAidlDefinition(out, enumType);
    } else {
        out << "// TODO: Fix this " << mNamedType.definedName() << "\n";
    }
}

}  // namespace android