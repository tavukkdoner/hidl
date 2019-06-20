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
#include <hidl-util/Formatter.h>
#include <sstream>
#include <tuple>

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

bool Lint::operator<(const Lint& other) const {
    return std::tie(mLocation, mLevel, mMessage) <
           std::tie(other.mLocation, other.mLevel, other.mMessage);
}

Lint&& Lint::operator<<(const std::string& in) {
    mMessage += in;

    return std::move(*this);
}

enum Color { DEFAULT = 0, RED = 31, YELLOW = 33 };

static std::string setColor(Color color, bool bold = false) {
    std::string ret;
    ret += "\033[";
    if (bold) ret += "1";
    if (bold && color != DEFAULT) ret += ";";
    if (color != DEFAULT) ret += std::to_string(color);
    ret += "m";

    return ret;
}

static std::string getLocationString(const Location& location) {
    std::stringstream loc;
    loc << location;
    return loc.str();
}

void Lint::emit(Formatter& out) const {
    if (mLevel == WARNING) {
        out << setColor(YELLOW, true) << "WARNING: " << setColor(DEFAULT);
    } else {
        CHECK(mLevel == ERROR);
        out << setColor(RED, true) << "ERROR: " << setColor(DEFAULT);
    }

    out << setColor(DEFAULT, true) << getLocationString(mLocation) << setColor(DEFAULT) << ": "
        << mMessage << "\n";
}

void Lint::emitMachineReadable(Formatter& out) const {
    out << "<lint>\n";
    out.indent([&] {
        out << "<level>";

        if (mLevel == WARNING) {
            out << "warning";
        } else {
            CHECK(mLevel == ERROR);
            out << "error";
        }

        out << "</level>\n";
        out << "<location>" << getLocationString(mLocation) << "</location>\n";
        out << "<message>" << mMessage << "</message>\n";
    });
    out << "</lint>\n";
}
}  // namespace android