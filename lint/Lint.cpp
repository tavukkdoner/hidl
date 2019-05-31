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

#include "Lint.h"

#include <android-base/logging.h>
#include <iostream>

#include "Location.h"

namespace android {
Lint::Lint(LintLevel level, const Location& location, const std::string& message)
    : mLevel(level), mLocation(location), mMessage(message) {}

LintLevel Lint::getLevel() const {
    return mLevel;
}

const Location& Lint::getLocation() const {
    return mLocation;
}

const std::string& Lint::getMessage() const {
    return mMessage;
}

Lint&& Lint::operator<<(const std::string& in) {
    mMessage += in;

    return std::move(*this);
}

enum Color { RED = 31, YELLOW = 33 };

static std::string getColoredString(Color color, bool bold, const std::string& str) {
    std::string ret;
    ret += "\033[";
    if (bold) ret += "1;";
    if (color != NONE) ret += std::to_string(color);
    ret += "m";
    ret += str;
    ret += "\033[m";

    return ret;
}

std::ostream& operator<<(std::ostream& os, const Lint& lint) {
    if (lint.getLevel() == WARNING) {
        os << getColoredString(YELLOW, true, "WARNING: ");
    } else {
        CHECK(lint.getLevel() == ERROR);
        os << getColoredString(RED, true, "ERROR: ");
    }

    return os << "\033[1m" << lint.getLocation() << "\033[0m"
              << ": " << lint.getMessage() << std::endl;
}
}  // namespace android