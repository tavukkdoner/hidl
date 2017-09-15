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

#include "Coordinator.h"
#include "EnumType.h"
#include "HidlTypeAssertion.h"
#include "Interface.h"
#include "Method.h"
#include "Reference.h"
#include "ScalarType.h"
#include "Scope.h"

#include <algorithm>
#include <hidl-util/Formatter.h>
#include <hidl-util/StringHelper.h>
#include <android-base/logging.h>
#include <string>
#include <vector>

namespace android {

status_t AST::generateCppAdapter(const std::string &outputPath) const {
    status_t err = OK;

    err = generateCppAdapterHeader(outputPath);
    if (err != OK) return err;
    err = generateCppAdapterSource(outputPath);

    return err;
}

status_t AST::generateCppAdapterHeader(const std::string &outputPath) const {
    if (!AST::isInterface()) {
        return OK;
    }

    const std::string klassName = getInterface()->getAdapterName();

    std::string path = outputPath;
    path.append(mCoordinator->convertPackageRootToPath(mPackage));
    path.append(mCoordinator->getPackagePath(mPackage, true /* relative */));
    path.append(klassName);
    path.append(".h");

    CHECK(Coordinator::MakeParentHierarchy(path));
    FILE *file = fopen(path.c_str(), "w");

    if (file == NULL) {
        return -errno;
    }

    Formatter out(file);

    const std::string guard = makeHeaderGuard(klassName, false /* indicateGenerated */);

    out << "#ifndef " << guard << "\n";
    out << "#define " << guard << "\n\n";

    generateCppPackageInclude(out, mPackage, getInterface()->localName());

    enterLeaveNamespace(out, true /* enter */);
    out.endl();

    const std::string mockName = getInterface()->fqName().cppName();

    out << "class " << klassName << " : public " << mockName << " ";
    out.block([&] {
        out << "typedef " << mockName << " Pure;\n";

        out << klassName << "(::android::sp<" << mockName  << "> impl);\n";

        generateMethods(out, [&](const Method *method, const Interface* /* interface */) {
            if (method->isHidlReserved()) {
                return OK;
            }

            out << "virtual ";
            method->generateCppSignature(out);
            out << " override;\n";

            return OK;
        });
        out << "private:\n";
        out << "::android::sp<" << mockName << "> mImpl;\n";

    }) << ";\n\n";

    enterLeaveNamespace(out, false /* enter */);

    out << "#endif // " << guard << "\n";

    return OK;
}

status_t AST::generateCppAdapterSource(const std::string &outputPath) const {
    if (!AST::isInterface()) {
        return OK;
    }

    const std::string klassName = getInterface()->getAdapterName();

    std::string path = outputPath;
    path.append(mCoordinator->convertPackageRootToPath(mPackage));
    path.append(mCoordinator->getPackagePath(mPackage, true /* relative */));
    path.append(klassName);
    path.append(".cpp");

    CHECK(Coordinator::MakeParentHierarchy(path));
    FILE *file = fopen(path.c_str(), "w");

    if (file == NULL) {
        return -errno;
    }

    Formatter out(file);

    generateCppPackageInclude(out, mPackage, getInterface()->localName());
    generateCppPackageInclude(out, mPackage, klassName);
    out.endl();

    enterLeaveNamespace(out, true /* enter */);
    out.endl();

    const std::string mockName = getInterface()->fqName().cppName();

    out << klassName
        << "::"
        << klassName
        << "(::android::sp<"
        << mockName 
        << "> impl) : mImpl(impl) {}";

    generateMethods(out, [&](const Method *method, const Interface* /* interface */) {
        generateAdapterMethod(out, method);
        return OK;
    });

    enterLeaveNamespace(out, false /* enter */);
    out.endl();

    return OK;
}

void AST::generateAdapterMethod(Formatter& out, const Method *method) const {
    if (method->isHidlReserved()) {
        return;
    }

    const std::string klassName = getInterface()->getAdapterName();

    method->generateCppSignature(out, klassName);
    out.block([&] {
        out << "// FIXME WRAP OTHER INTERFACES\n";
        out << "return mImpl->" << method->name() << "(";
        out.join(method->args().begin(), method->args().end(), ", ", [&](auto arg) {
            out << arg->name();
        });
        if (!method->canElideCallback()) {
            if (!method->args().empty()) {
                out << ", ";
            }
            out << "_hidl_cb";
        }
        out << ");\n";
    }).endl();
}

}  // namespace android