/*
 * Copyright (C) 2017 The Android Open Source Project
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
#include "FileHash.h"

#include <unistd.h>

#include <fstream>
#include <iostream>

#include <openssl/sha.h>

#define BUFFER_SIZE getpagesize()

namespace android {

// static
std::unique_ptr<uint8_t[]> FileHash::sha1(const char *path) {
    std::unique_ptr<char[]> bufferPtr(new char[BUFFER_SIZE]);
    char *buf = bufferPtr.get();
    SHA_CTX context;
    if (!SHA1_Init(&context)) {
        return nullptr;
    }
    std::ifstream stream(path);
    if (!stream.is_open()) {
        return nullptr;
    }
    while(stream.read(buf, BUFFER_SIZE)) {
        if (!SHA1_Update(&context, buf, BUFFER_SIZE)) {
            return nullptr;
        }
    }
    if (!SHA1_Update(&context, buf, stream.gcount())) {
        return nullptr;
    }
    std::unique_ptr<uint8_t[]> result(new uint8_t[sSha1Length]);
    if (!SHA1_Final(result.get(), &context)) {
        return nullptr;
    }
    return result;
}

const size_t FileHash::sSha1Length = SHA_DIGEST_LENGTH;

}  // namespace android
