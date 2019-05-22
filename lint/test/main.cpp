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

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <hidl-util/StringHelper.h>

#include <string>
#include <vector>

#include "../Lint.h"
#include "../LintRegistry.h"
#include "Coordinator.h"

using ::testing::HasSubstr;

namespace android {
class HidlLintTest : public ::testing::Test {
  protected:
    Coordinator coordinator;

    void SetUp() override {
        // Implicit const cast is bad. However, parseOptions doesn't modify the individual strings,
        // just the order of them.
        char* argv[2] = {(char*)"hidl-lint",
                         (char*)"-rlint_test:system/tools/hidl/lint/test/interfaces"};
        coordinator.parseOptions(2, argv, "", [](int /* opt */, char* /* optarg */) {});
    }

    void getLintsForHal(const std::string& name, std::vector<Lint>* errors) {
        std::vector<FQName> targets;

        FQName fqName;
        if (!FQName::parse(name, &fqName)) {
            FAIL() << "Could not parse fqName: " << name;
        }

        if (fqName.isFullyQualified()) {
            targets.push_back(fqName);
        } else {
            status_t err = coordinator.appendPackageInterfacesToVector(fqName, &targets);
            if (err != OK) {
                FAIL() << "Could not get sources for: " << name;
            }
        }

        for (const FQName& fqName : targets) {
            AST* ast = coordinator.parse(fqName);
            if (ast == nullptr) {
                FAIL() << "Could not parse " << fqName.name() << ". Aborting.";
            }

            LintRegistry::get()->runAllLintFunctions(*ast, errors);
        }
    }
};

#define EXPECT_NO_LINT(interface)           \
    {                                       \
        std::vector<Lint> errors;           \
        getLintsForHal(interface, &errors); \
        EXPECT_EQ(0, errors.size());        \
    }

#define EXPECT_LINT(interface, errorMsg)                          \
    {                                                             \
        std::vector<Lint> errors;                                 \
        getLintsForHal(interface, &errors);                       \
        EXPECT_EQ(1, errors.size());                              \
        EXPECT_THAT(errors[0].getMessage(), HasSubstr(errorMsg)); \
    }

TEST_F(HidlLintTest, OnewayLintTest) {
    // Has no errors (empty). Lint size should be 0.
    EXPECT_NO_LINT("lint_test.oneway@1.0::IEmpty");

    // Only has either oneway or nononeway methods. Lint size should be 0.
    EXPECT_NO_LINT("lint_test.oneway@1.0::IOneway");
    EXPECT_NO_LINT("lint_test.oneway@1.0::INonOneway");

    // A child of a mixed interface should not trigger a lint if it is oneway/nononeway.
    // Lint size should be 0
    EXPECT_NO_LINT("lint_test.oneway@1.0::IMixedOnewayChild");
    EXPECT_NO_LINT("lint_test.oneway@1.0::IMixedNonOnewayChild");

    // A child with the same oneway type should not trigger a lint. Lint size should be 0.
    EXPECT_NO_LINT("lint_test.oneway@1.0::IOnewayChild");
    EXPECT_NO_LINT("lint_test.oneway@1.0::INonOnewayChild");

    // This interface is mixed. Should have a lint.
    EXPECT_LINT("lint_test.oneway@1.0::IMixed", "IMixed has both oneway and non-oneway methods.");

    // Regardless of parent, if interface is mixed, it should have a lint.
    EXPECT_LINT("lint_test.oneway@1.0::IMixedMixedChild",
                "IMixedMixedChild has both oneway and non-oneway methods.");

    // When onewaytype is different from parent it should trigger a lint.
    EXPECT_LINT("lint_test.oneway@1.0::IOnewayOpposite",
                "IOnewayOpposite should only have oneway methods");

    EXPECT_LINT("lint_test.oneway@1.0::INonOnewayOpposite",
                "INonOnewayOpposite should only have non-oneway methods");
}
}  // namespace android