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

#include <iostream>
#include <vector>

#include "AST.h"
#include "Interface.h"
#include "Lint.h"
#include "Method.h"

namespace android {

enum InterfaceMethodType { NONE = 0, ONEWAY = 1, TWOWAY = 2, MIXED = 3 };

// This function returns what kind of methods the interface contains
InterfaceMethodType getInterfaceType(const Interface* iface, bool includeParentMethods) {
    // Don't consider IBase since it is always mixed.
    // IBase doesn't have a super type but everything else does
    if (iface == nullptr || iface->superType() == nullptr) {
        return NONE;
    }

    bool oneway = false;
    bool twoway = false;

    std::vector<Method*> methods = iface->userDefinedMethods();
    if (methods.empty()) {
        return NONE;
    }

    for (auto method : methods) {
        if (method->isOneway()) {
            oneway = true;
        } else {
            twoway = true;
        }

        if (oneway && twoway) {
            return MIXED;
        }
    }

    if (includeParentMethods) {
        InterfaceMethodType parentType = getInterfaceType(iface->superType(), true);

        if (parentType == ONEWAY) {
            oneway = true;
        } else if (parentType == TWOWAY) {
            twoway = true;
        } else if (parentType == MIXED) {
            // Don't consider NONE
            // Since this interface would also be mixed by extension
            return MIXED;
        }
    }

    if (oneway && twoway) {
        return MIXED;
    } else if (oneway) {
        return ONEWAY;
    } else if (twoway) {
        return TWOWAY;
    }

    LINT_FATAL << "Functions are neither oneway nor nononeway?: " << iface->location();
    exit(1);
}

std::vector<Lint> hidl::lint::onewayLint(AST* ast) {
    std::vector<Lint> errors;

    if (!ast->isInterface()) {
        // No interfaces so no oneway methods.
        return errors;
    }

    const Interface* iface = ast->getInterface();
    InterfaceMethodType ifaceType = getInterfaceType(iface, false);
    if (ifaceType == NONE) {
        // Can occur for empty interfaces
        return errors;
    }

    InterfaceMethodType parentType = getInterfaceType(iface->superType(), true);
    if (ifaceType == MIXED) {
        // This interface in itself is MIXED. Flag to user.
        errors.push_back(Lint(WARNING, iface->location(),
                              iface->typeName() + " has both oneway and nononeway functions.\n"
                                                  "It should only contain one of the two.\n"));
    } else {
        if (parentType == NONE || parentType == MIXED) {
            // parents are mixed or don't have type, while this interface has only one type of
            // method. not an issue.
            return errors;
        }

        if (parentType != ifaceType) {
            // type mismatch raise warning.
            errors.push_back(Lint(WARNING, iface->location(),
                                  iface->typeName() + " should only have " +
                                          (parentType == ONEWAY ? "oneway" : "nononeway") +
                                          " methods like its parent.\n"));
        }
    }

    return errors;
}

}  // namespace android
