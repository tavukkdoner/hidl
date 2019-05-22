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
#include "LintRegistry.h"
#include "Method.h"

namespace android {

enum InterfaceMethodType { NONE = 0, ONEWAY = 1, TWOWAY = 2, MIXED = ONEWAY | TWOWAY };

// To use InterfaceMethodType as a bitfield
inline InterfaceMethodType operator|(InterfaceMethodType lhs, InterfaceMethodType rhs) {
    using T = std::underlying_type_t<InterfaceMethodType>;
    return static_cast<InterfaceMethodType>(static_cast<T>(lhs) | static_cast<T>(rhs));
}

bool isIBase(const Interface* iface) {
    // IBase doesn't have a super type but everything else does.
    return iface->superType() == nullptr;
}

// This function returns what kind of methods the interface contains
InterfaceMethodType getInterfaceOnewayType(const Interface* iface, bool includeParentMethods) {
    // Don't consider IBase since it is always mixed.
    if (isIBase(iface)) {
        return NONE;
    }

    InterfaceMethodType onewayType = NONE;

    std::vector<Method*> methods = iface->userDefinedMethods();
    if (methods.empty()) {
        return includeParentMethods ? getInterfaceOnewayType(iface->superType(), true) : NONE;
    }

    for (auto method : methods) {
        if (method->isOneway()) {
            onewayType = onewayType | ONEWAY;
        } else {
            onewayType = onewayType | TWOWAY;
        }

        if (onewayType == MIXED) {
            return onewayType;
        }
    }

    if (includeParentMethods) {
        onewayType = onewayType | getInterfaceOnewayType(iface->superType(), true);
    }

    if (onewayType == NONE) {
        std::cerr << "ERROR: Functions are neither oneway nor non-oneway?: " << iface->location()
                  << std::endl;
        exit(1);
    } else {
        return onewayType;
    }
}

namespace hidl {
namespace lint {

void onewayLint(AST* ast, std::vector<Lint>& errors) {
    if (!ast->isInterface()) {
        // No interfaces so no oneway methods.
        return;
    }

    const Interface* iface = ast->getInterface();
    // FIXME: CHECK(iface != nullptr); // since ast->isInterface(), getInterface() should not be
    // nullptr

    InterfaceMethodType ifaceType = getInterfaceOnewayType(iface, false);
    if (ifaceType == NONE) {
        // Can occur for empty interfaces
        return;
    }

    InterfaceMethodType parentType = getInterfaceOnewayType(iface->superType(), true);
    if (ifaceType == MIXED) {
        // This interface in itself is MIXED. Flag to user.
        errors.push_back(std::move(Lint(WARNING, iface->location())
                                   << iface->typeName()
                                   << " has both oneway and non-oneway functions.\n"
                                   << "It should only contain one of the two.\n"));
    } else {
        if (parentType == NONE || parentType == MIXED) {
            // parents are mixed or don't have type, while this interface has only one type of
            // method. parentType => MIXED would have generated a lint on the parent interface.
            return;
        }

        if (parentType != ifaceType) {
            // type mismatch raise warning.
            // FIXME: Allow copy ctor and copy assignment to get rid of std::move
            errors.push_back(std::move(Lint(WARNING, iface->location())
                                       << iface->typeName() << " should only have "
                                       << (parentType == ONEWAY ? "oneway" : "non-oneway")
                                       << " methods like its parent.\n"));
        }
    }
}

}  // namespace lint
}  // namespace hidl

REGISTER_LINT(hidl::lint::onewayLint);

}  // namespace android
