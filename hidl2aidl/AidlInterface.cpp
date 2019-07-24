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
#include <hidl-util/FQName.h>
#include <hidl-util/Formatter.h>
#include <hidl-util/StringHelper.h>
#include <vector>

#include "AidlHelper.h"
#include "AidlInterface.h"
#include "AidlType.h"
#include "Coordinator.h"
#include "Interface.h"
#include "Method.h"
#include "NamedType.h"
#include "Reference.h"
#include "Type.h"

namespace android {

AidlInterface::AidlInterface(const Interface& interface) : mInterface(interface) {}

static void emitAidlMethodParams(Formatter& out, const std::vector<NamedReference<Type>*> args,
                                 const std::string& prefix) {
    out.join(args.begin(), args.end(), ", ", [&](const NamedReference<Type>* arg) {
        AidlType aidlType(*arg->get());
        out << prefix << aidlType.getAidlType() << " " << arg->name();
    });
}

void AidlInterface::emitAidlDefinition(const Coordinator& coordinator) const {
    Formatter out(coordinator.getFormatter(mInterface.fqName(),
                                           Coordinator::Location::GEN_SANITIZED,
                                           AidlHelper::getAidlName(mInterface)));

    out << "// FIXME: license file if you have one\n\n";
    out << "package " << mInterface.fqName().javaPackage() << ";\n\n";

    // std::set<FQName> allImportSet;
    // ast->getAllImportedNames(&allImportSet);
    // for (const FQName& fqName : allImportSet) {
    //     if (fqName.getPackageAndVersion() == gIBaseFqName.getPackageAndVersion()) continue;

    //     out << "import " << fqName.javaName() << ";\n";
    // }

    mInterface.emitDocComment(out);

    if (mInterface.superType() && mInterface.superType()->fqName() != gIBaseFqName) {
        out << "// Interface inherits from " << mInterface.superType()->fqName().string()
            << " but AIDL does not support interface inheritance.\n";
    }

    out << "interface " << mInterface.fqName().name() << " ";
    out.block([&] {
        for (const NamedType* type : mInterface.getSubTypes()) {
            NamedAidlType aidlType(*type);
            aidlType.emitAidlDefinition(coordinator);
        }

        std::vector<const Method*> methods;
        for (const Interface* iface : mInterface.typeChain()) {
            const std::vector<Method*> userDefined = iface->userDefinedMethods();
            methods.insert(methods.end(), userDefined.begin(), userDefined.end());
        }

        out.join(methods.begin(), methods.end(), "\n", [&](const Method* method) {
            method->emitDocComment(out);

            std::vector<NamedReference<Type>*> results;
            for (NamedReference<Type>* res : method->results()) {
                if (StringHelper::Uppercase(res->name()) == "STATUS") {
                    out << "// Ignoring result " << res->get()->getJavaType() << " " << res->name()
                        << " since AIDL has built in status types.\n";
                } else {
                    results.push_back(res);
                }
            }

            std::string returnType = "void";
            if (results.size() == 1) {
                AidlType aidlType(*results[0]->get());
                returnType = aidlType.getAidlType();

                out << "// Adding return type to method instead of out param "
                    << results[0]->get()->getJavaType() << " " << results[0]->name()
                    << " since there is only one return value.\n";
                results.clear();
            }

            if (method->isOneway()) out << "oneway ";
            out << returnType << " " << method->name() << "(";
            emitAidlMethodParams(out, method->args(), "in ");

            // Join these
            if (!results.empty()) {
                if (!method->args().empty()) out << ", ";
                emitAidlMethodParams(out, results, "out ");
            }

            out << ");\n";
        });
    });
}

}  // namespace android
