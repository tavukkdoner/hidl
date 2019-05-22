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

#include <iostream>

#include "Location.h"

namespace android {
Lint::Lint(LintLevel level, const Location& location, const std::string& message)
    : mLevel(level), mLocation(location), mMessage(message) {}

Lint::Lint(Lint&& other)
    : mLevel(std::move(other.mLevel)),
      mLocation(std::move(other.mLocation)),
      mMessage(std::move(other.mMessage)) {}

Lint& Lint::operator=(Lint&& other) {
    if (this != &other) {
        mLevel = std::move(other.mLevel);
        mLocation = std::move(other.mLocation);
        mMessage = std::move(other.mMessage);
    }

    return *this;
}

LintLevel Lint::getLevel() const {
    return mLevel;
}

const Location& Lint::getLocation() const {
    return mLocation;
}

const std::string& Lint::getMessage() const {
    return mMessage;
}

Lint& Lint::operator<<(const std::string& in) {
    mMessage += in;

    return *this;
}

std::ostream& operator<<(std::ostream& os, const Lint& lint) {
    if (lint.getLevel() == WARNING) {
        os << "WARNING: ";
    } else {
        os << "ERROR: ";
    }

    return os << lint.getLocation() << ": " << lint.getMessage() << std::endl;
}
}  // namespace android