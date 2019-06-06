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
#include <android-base/parseint.h>
#include <hidl-util/FQName.h>

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

#include "AST.h"
#include "Interface.h"
#include "Lint.h"
#include "LintRegistry.h"
#include "Method.h"

namespace android {
static std::string getSanitizedMethodName(const Method& method) {
    size_t underscore = method.name().find("_");
    return (underscore == std::string::npos) ? method.name() : method.name().substr(0, underscore);
}

static bool isMethodVersionCorrect(const Method& method, const FQName& fqName) {
    size_t underscore = method.name().find("_");
    CHECK(underscore != std::string::npos);  // only called on versionedMethods

    std::string version = method.name().substr(underscore + 1);  // don't include _
    underscore = version.find("_");

    // does not contain both major and minor versions
    if (underscore == std::string::npos) return false;

    size_t major;
    if (!base::ParseUint(version.substr(0, underscore), &major)) {
        // could not parse a major rev
        return false;
    }

    size_t minor;
    if (!base::ParseUint(version.substr(underscore + 1), &minor)) {
        // could not parse a minor rev
        return false;
    }

    return (major == fqName.getPackageMajorVersion()) && (minor == fqName.getPackageMinorVersion());
}

static void methodVersions(const AST& ast, std::vector<Lint>* errors) {
    const Interface* iface = ast.getInterface();
    if (iface == nullptr) {
        // No interfaces so no methods.
        return;
    }

    const std::vector<Method*>& methods = iface->userDefinedMethods();
    for (Method* method : methods) {
        if (method->name().find("_") == std::string::npos) continue;

        // the method has been versioned
        if (isMethodVersionCorrect(*method, ast.package())) {
            // Ensure that a supertype contains the method
            std::string methodName = getSanitizedMethodName(*method);
            bool foundMethod = false;
            for (const Interface* superType : iface->superTypeChain()) {
                const std::vector<Method*>& superMethods = superType->userDefinedMethods();
                auto foundInSuper = std::find_if(
                        superMethods.begin(), superMethods.end(), [&](Method* superMethod) -> bool {
                            return getSanitizedMethodName(*superMethod) == methodName;
                        });

                if (foundInSuper != superMethods.end()) {
                    foundMethod = true;
                    break;
                }
            }

            if (!foundMethod) {
                errors->push_back(Lint(WARNING, method->location())
                                  << "Could not find method " << methodName
                                  << " in any of the super types.\n"
                                  << "Should only use the method_X_Y naming convention when the "
                                  << "method is replacing an older version of the same method.\n");
            }
        } else {
            errors->push_back(
                    Lint(WARNING, method->location())
                    << method->name()
                    << " is named incorrectly. The method_X_Y naming convention requires X to be "
                    << "the major revision and Y to be the minor revision of the package.\n");
        }
    }
}

REGISTER_LINT(methodVersions);
}  // namespace android
