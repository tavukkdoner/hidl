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
#define LOG_TAG "hidl-gen result"

#include "Result.h"

#include <android-base/logging.h>
#include <iostream>

namespace android {
namespace details {

void abort(const std::string &reason) {
    CHECK(false) << reason;
}

void error(const std::string &reason) {
    std::cerr << reason << std::endl;
}

}  // namespace details
}  // namespace android

