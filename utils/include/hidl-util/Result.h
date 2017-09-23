/*
 * Copyright (C) 2016 The Android Open Source Project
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

#ifndef RESULT_H_

#define RESULT_H_

#include <cstddef>
#include <string>

namespace android {

namespace details {
void abort(const std::string &reason);
void error(const std::string &reason);
}  // namespace details

template<typename T>
class Result {
    T mValue;
    const std::string mError;

    explicit Result(const std::string &error) : mError(error) {
        if (isOk()) details::abort("Error message must be present.");
    }

   public:
    Result(std::nullptr_t) = delete;
    Result(T value) : mValue(value) {}

    template<typename U>
    static Result of(Result<U> other) {
        if (other.isOk()) details::abort("Can't convert valid result to other type.");

        return Result(other.getError());
    }

    static Result error(const std::string &error) {
        return Result(error);
    }

    bool isOk() const { return mError.empty(); }

    const std::string &getError() const {
        if (isOk()) details::abort("Error message retrieved from valid Result.");

        return mError;
    }

    void emitError() const {
        details::error("ERROR: " + getError());
    }

    T& value() {
        if (!isOk()) details::abort("Ref retrieved from an invalid Result.");
        return mValue;
    }
    const T& value() const {
        if (!isOk()) details::abort("Ref retrieved from an invalid Result: " + getError());
        return mValue;
    }
};

}  // namespace android

#endif  // RESULT_H_