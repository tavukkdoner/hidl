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

#include <unordered_set>
#include <vector>

#include "AST.h"
#include "CompoundType.h"
#include "Lint.h"
#include "LintRegistry.h"
#include "Location.h"
#include "Scope.h"
#include "Type.h"

namespace android {

// Must only be called on compoundTypes. Scopes should go through lintUnionRecursively
static bool containsUnionAnywhere(const Type* type, std::unordered_set<const Type*>* visited) {
    CHECK(type->isCompoundType());

    if (visited->find(type) != visited->end()) return false;
    visited->insert(type);

    bool containsUnion = false;
    for (const auto* nextType : type->getDefinedTypes()) {
        // Only scopes further define types, so should only consider those.
        if (!nextType->isScope()) continue;
        if (!nextType->isCompoundType()) continue;

        const CompoundType* compoundType = dynamic_cast<const CompoundType*>(nextType);
        if (compoundType->style() == CompoundType::Style::STYLE_UNION) {
            return true;
        }

        // Not a union type, so must be struct or safe_union
        // Definitely still in the same file.
        containsUnion |= containsUnionAnywhere(nextType, visited);
    }

    if (containsUnion) return true;

    for (const auto* nextRef : type->getReferences()) {
        // Only scopes further define types, so should only consider those.
        if (!nextRef->shallowGet()->isScope()) continue;

        // Referencing a scope (eg parent). Skip.
        if (!nextRef->shallowGet()->isCompoundType()) continue;

        const CompoundType* compoundType = dynamic_cast<const CompoundType*>(nextRef->shallowGet());
        if (compoundType->style() == CompoundType::Style::STYLE_UNION) {
            return true;
        }

        // Not a union type, so must be struct or safe_union
        containsUnion |= containsUnionAnywhere(compoundType, visited);
    }

    return containsUnion;
}

static void lintUnionRecursively(const Type* type, std::unordered_set<const Type*>* visited,
                                 std::vector<Lint>* errors) {
    CHECK(type->getParseStage() == Type::ParseStage::COMPLETED)
            << "type parsing is not yet complete";

    if (visited->find(type) != visited->end()) return;
    visited->insert(type);

    CHECK(type->isScope()) << "Only scopes contain defined types";
    // CHECK(!type->isCompoundType()) << "The root should not be a compound type";

    const Scope* scope = dynamic_cast<const Scope*>(type);
    for (const auto* nextType : scope->getDefinedTypes()) {
        // Only scopes further define types, so should only consider those.
        if (!nextType->isScope()) continue;

        if (!nextType->isCompoundType()) {
            // if the type is not compound then it cannot be a union type, but can contain one.
            lintUnionRecursively(nextType, visited, errors);
            continue;
        }

        const CompoundType* compoundType = dynamic_cast<const CompoundType*>(nextType);
        if (compoundType->style() == CompoundType::Style::STYLE_UNION) {
            errors->push_back(Lint(WARNING, compoundType->location())
                              << compoundType->typeName() << " is defined as a Union type.\n"
                              << "Union types should not be used since they are not "
                              << "supported in Java and are not type safe. Prefer using "
                              << "safe_union instead.\n");
            continue;
        }

        // Not a union type, so must be struct or safe_union
        // Definitely still in the same file.
        lintUnionRecursively(nextType, visited, errors);
    }

    for (const auto* nextRef : scope->getReferences()) {
        // Only scopes further define types, so should only consider those.
        if (!nextRef->shallowGet()->isScope()) continue;

        // Referencing a scope (eg parent). Skip.
        if (!nextRef->shallowGet()->isCompoundType()) continue;

        const CompoundType* compoundType = dynamic_cast<const CompoundType*>(nextRef->shallowGet());
        if (compoundType->style() == CompoundType::Style::STYLE_UNION) {
            // The reference was not from this scope
            if (!Location::inSameFile(scope->location(), nextRef->location())) continue;

            errors->push_back(Lint(WARNING, nextRef->location())
                              << "Reference to Union type: " << compoundType->typeName()
                              << " located in " << compoundType->location().begin().filename()
                              << "\n"
                              << "Union types should not be used since they are not "
                              << "supported in Java and are not type safe. Prefer using "
                              << "safe_union instead.\n");
            continue;
        }

        if (containsUnionAnywhere(compoundType, visited)) {
            // The struct contains a reference to a union somewhere
            errors->push_back(Lint(WARNING, nextRef->location())
                              << "Reference to struct: " << compoundType->typeName()
                              << " located in " << compoundType->location().begin().filename()
                              << " contains a union type.\n"
                              << "Union types should not be used since they are not "
                              << "supported in Java and are not type safe. Prefer using "
                              << "safe_union instead.\n");
        }
    }
}

static void safeunionLint(const AST& ast, std::vector<Lint>* errors) {
    // Should lint if it contains a union type at any level
    std::unordered_set<const Type*> visited;

    lintUnionRecursively(&ast.getRootScope(), &visited, errors);
}

REGISTER_LINT(safeunionLint);

}  // namespace android