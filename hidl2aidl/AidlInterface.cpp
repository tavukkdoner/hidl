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

#include <android-base/logging.h>
#include <hidl-util/Formatter.h>

#include "AidlInterface.h"
#include "AidlType.h"
#include "Interface.h"
#include "Method.h"
#include "Reference.h"
#include "Type.h"

namespace android {

AidlInterface::AidlInterface(const Interface* interface) : mInterface(interface) {
    CHECK(mInterface);
}

static void emitAidlMethodParams(Formatter& out, const std::vector<NamedReference<Type>*> args,
                                 const std::string& prefix) {
    out.join(args.begin(), args.end(), ", ", [&](const NamedReference<Type>* arg) {
        AidlType aidlType(arg->get());
        out << prefix << aidlType.getAidlType() << " " << arg->name();
    });
}

void AidlInterface::emitAidlDefinition(Formatter& out) const {
    out << "interface " << mInterface->fqName().name() << " ";
    out.block([&] {
        // for (const Type* type : mInterface->getDefinedTypes()) {
        //     out << type->getJavaType() << "\n";
        // }

        std::vector<const Method*> methods;
        for (const Interface* iface : mInterface->typeChain()) {
            const std::vector<Method*> userDefined = iface->userDefinedMethods();
            methods.insert(methods.end(), userDefined.begin(), userDefined.end());
        }

        out.join(methods.begin(), methods.end(), "\n", [&](const Method* method) {
            if (method->isOneway()) out << "oneway ";
            out << "void " << method->name() << "(";
            emitAidlMethodParams(out, method->args(), "in ");

            // Join these
            if (!method->results().empty()) {
                if (!method->args().empty()) out << ", ";
                emitAidlMethodParams(out, method->results(), "out ");
            }

            out << ");\n";
        });
    });
}

}  // namespace android