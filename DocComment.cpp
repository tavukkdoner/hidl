/*
 * Copyright (C) 2018 The Android Open Source Project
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

#include "DocComment.h"

#include <android-base/strings.h>
#include <hidl-util/StringHelper.h>

#include <cctype>
#include <sstream>

#include "Location.h"

namespace android {

DocComment::DocComment(const std::string& comment, const Location& location) : mLocation(location) {
    std::vector<std::string> lines = base::Split(base::Trim(comment), "\n");

    bool foundFirstLine = false;

    std::ostringstream is;
    for (size_t l = 0; l < lines.size(); l++) {
        const std::string& line = lines[l];

        // Delete prefixes like "    * ", "   *", or "    ".
        size_t idx = 0;
        for (; idx < line.size() && isspace(line[idx]); idx++)
            ;
        if (idx < line.size() && line[idx] == '*') idx++;
        if (idx < line.size() && line[idx] == ' ') idx++;

        const std::string& sanitizedLine = line.substr(idx);
        int i = sanitizedLine.size();
        for (; i > 0 && isspace(sanitizedLine[i - 1]); i--)
            ;

        // Either the size is 0 or everything was whitespace.
        bool isEmptyLine = i == -1;

        foundFirstLine = foundFirstLine || !isEmptyLine;
        if (!foundFirstLine) continue;

        if (isEmptyLine) {
            is << "\n";
        } else {
            is << sanitizedLine.substr(0, i) << "\n";
        }
    }

    mComment = is.str();
}

void DocComment::merge(const DocComment* comment) {
    mComment = mComment + "\n\n" + comment->mComment;
    mLocation.setLocation(mLocation.begin(), comment->mLocation.end());
}

void DocComment::emit(Formatter& out, CommentType type) const {
    switch (type) {
        case CommentType::DEFAULT:
            out << "/**\n";
            break;
        case CommentType::MULTILINE:
            out << "/*\n";
            break;
    }

    out.setLinePrefix(" *");

    std::vector<std::string> lines = base::Split(base::Trim(mComment), "\n");
    for (const std::string& line : lines) {
        if (line.empty()) {
            out << "\n";
        } else {
            out << " " << line << "\n";
        }
    }

    out.unsetLinePrefix();
    out << " */\n";
}

}  // namespace android
