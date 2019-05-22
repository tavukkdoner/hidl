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

#include "Coordinator.h"
#include "Lint.h"
#include "LintRegistry.h"

using ::testing::HasSubstr;

namespace android {
class HidlLintTest : public ::testing::Test {
  protected:
    Coordinator coordinator;

    void SetUp() override {
        std::string error;
        status_t err = coordinator.addPackagePath(
                "lint_test", "system/tools/hidl/test/lint_test/interfaces", &error);
        if (err != OK) {
            FAIL() << "Could not add package path.";
        }

        const char* ANDROID_BUILD_TOP = getenv("ANDROID_BUILD_TOP");
        if (ANDROID_BUILD_TOP != nullptr) {
            coordinator.setRootPath(ANDROID_BUILD_TOP);
        } else {
            FAIL() << "$ANDROID_BUILD_TOP not set.";
        }

        coordinator.addDefaultPackagePath("android.hardware", "hardware/interfaces");
        coordinator.addDefaultPackagePath("android.hidl", "system/libhidl/transport");
        coordinator.addDefaultPackagePath("android.frameworks", "frameworks/hardware/interfaces");
        coordinator.addDefaultPackagePath("android.system", "system/hardware/interfaces");
    }

    void getLintsForHal(const std::string& name, std::vector<Lint>& errors) {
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
                std::cerr << "ERROR: Could not parse " << fqName.name() << ". Aborting."
                          << std::endl;
                exit(1);
            }

            LintRegistry::getLintRegistry()->runAllLintFunctions(ast, errors);
        }
    }

    // void TearDown() override;
};

TEST_F(HidlLintTest, OnewayLintTest) {
    std::vector<Lint> errors;

    // Has no errors (empty). Lint size should be 0.
    getLintsForHal("lint_test.oneway@1.0::IEmpty", errors);

    // Only has either oneway or nononeway methods. Lint size should be 0.
    getLintsForHal("lint_test.oneway@1.0::IOneway", errors);
    getLintsForHal("lint_test.oneway@1.0::INonOneway", errors);

    // A child of a mixed interface should not trigger a lint if it is oneway/nononeway.
    // Lint size should be 0
    getLintsForHal("lint_test.oneway@1.0::IMixedOnewayChild", errors);
    getLintsForHal("lint_test.oneway@1.0::IMixedNonOnewayChild", errors);

    // A child with the same oneway type should not trigger a lint. Lint size should be 0.
    getLintsForHal("lint_test.oneway@1.0::IOnewayChild", errors);
    getLintsForHal("lint_test.oneway@1.0::INonOnewayChild", errors);

    EXPECT_EQ(0, errors.size());

    // This interface is mixed. Should have a lint.
    getLintsForHal("lint_test.oneway@1.0::IMixed", errors);
    EXPECT_EQ(1, errors.size());
    EXPECT_THAT(errors[0].getMessage(),
                HasSubstr("IMixed has both oneway and non-oneway methods."));

    errors.clear();

    // Regardless of parent, if interface is mixed, it should have a lint.
    getLintsForHal("lint_test.oneway@1.0::IMixedMixedChild", errors);
    EXPECT_EQ(1, errors.size());
    EXPECT_THAT(errors[0].getMessage(),
                HasSubstr("IMixedMixedChild has both oneway and non-oneway methods."));

    errors.clear();

    // When onewaytype is different from parent it should trigger a lint.
    getLintsForHal("lint_test.oneway@1.0::IOnewayOpposite", errors);
    EXPECT_EQ(1, errors.size());
    EXPECT_THAT(errors[0].getMessage(),
                HasSubstr("IOnewayOpposite should only have oneway methods"));

    errors.clear();

    getLintsForHal("lint_test.oneway@1.0::INonOnewayOpposite", errors);
    EXPECT_EQ(1, errors.size());
    EXPECT_THAT(errors[0].getMessage(),
                HasSubstr("INonOnewayOpposite should only have non-oneway methods"));

    errors.clear();

    // Running it on the whole module should only give 4 errors. It shouldn't generate more lints
    // just because it is running on the whole module.
    getLintsForHal("lint_test.oneway@1.0", errors);
    EXPECT_EQ(4, errors.size());
}
}  // namespace android