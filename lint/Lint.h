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

#ifndef LINT_H_

#define LINT_H_

#include <string>
#include <vector>

#include "Location.h"

namespace android {
struct AST;

enum LintLevel { WARNING = 0, ERROR = 1 };

struct Lint {
    Lint(LintLevel level, Location location, const std::string& message);

    LintLevel getLevel() const;
    Location getLocation() const;
    std::string getMessage() const;

  private:
    LintLevel mLevel;
    Location mLocation;
    std::string mMessage;
};

struct LintOutput {
    LintOutput(bool fatal, LintLevel level);
    LintOutput(bool fatal, const Lint& lint);
    LintOutput(bool fatal, LintLevel level, const Location& location);
    LintOutput(const LintOutput&) = delete;
    LintOutput& operator=(const LintOutput&) = delete;
    ~LintOutput();

    std::ostream& mOs;

  private:
    bool mFatal;
};

#define LINT_ERROR(CONTEXT) ::LintOutput(false /*fatal*/, (CONTEXT) /* lint */).mOs

// FIXME: should FATAL be a LintLevel?
// called if something goes wrong while running the lints
#define LINT_FATAL LintOutput(true /*fatal*/, ERROR /* level */).mOs

namespace hidl {
namespace lint {

std::vector<Lint> onewayLint(AST* ast);

}  // namespace lint
}  // namespace hidl
}  // namespace android

#endif  // LINT_H_