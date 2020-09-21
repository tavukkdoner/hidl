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

#include <translate.h>

#include <gtest/gtest.h>

class Hidl2aidlTranslateTest : public ::testing::Test {};

TEST_F(Hidl2aidlTranslateTest, Onlyin10) {
    hidl2aidl::test::V1_0::OnlyIn10 source;
    source.str = "Hello";
    aidl::hidl2aidl::test::OnlyIn10 dest = translateOnlyIn10(source);
    EXPECT_EQ(source.str, dest.str);
}

TEST_F(Hidl2aidlTranslateTest, OnlyIn11) {
    hidl2aidl::test::V1_1::OnlyIn11 source;
    source.str = 12;
    aidl::hidl2aidl::test::OnlyIn11 dest = translateOnlyIn11(source);
    EXPECT_EQ(source.str, dest.str);
}

TEST_F(Hidl2aidlTranslateTest, OverrideMe) {
    hidl2aidl::test::V1_1::OverrideMe source;
    source.a = "World";
    aidl::hidl2aidl::test::OverrideMe dest = translateOverrideMe(source);
    EXPECT_EQ(source.a, dest.a);
}

TEST_F(Hidl2aidlTranslateTest, Outer) {
    hidl2aidl::test::V1_1::Outer source;
    source.a = 12;
    source.v1_0.inner.a = 16;
    aidl::hidl2aidl::test::Outer dest = translateOuter(source);
    EXPECT_EQ(source.a, dest.a);
    EXPECT_EQ(source.v1_0.inner.a, dest.inner.a);
}

TEST_F(Hidl2aidlTranslateTest, OuterInner) {
    hidl2aidl::test::V1_0::Outer::Inner source;
    source.a = 12;
    aidl::hidl2aidl::test::OuterInner dest = translateOuterInner(source);
    EXPECT_EQ(source.a, dest.a);
}

TEST_F(Hidl2aidlTranslateTest, NameCollision) {
    hidl2aidl::test::V1_2::NameCollision source;
    source.reference.reference.a = 12;
    source.reference.b = "Fancy";
    source.c = "Car";
    aidl::hidl2aidl::test::NameCollision dest = translateNameCollision(source);
    EXPECT_EQ(source.reference.reference.a, dest.a);
    EXPECT_EQ(source.reference.b, dest.b);
    EXPECT_EQ(source.c, dest.c);
}

TEST_F(Hidl2aidlTranslateTest, IFooBigStruct) {
    hidl2aidl::test::V1_1::IFoo::BigStruct source;
    source.type = 12;
    source.value = 16;
    aidl::hidl2aidl::test::IFooBigStruct dest = translateIFooBigStruct(source);
    EXPECT_EQ(source.type, dest.type);
    EXPECT_EQ(source.value, dest.value);
}

TEST_F(Hidl2aidlTranslateTest, IBarInner) {
    hidl2aidl::test::V1_0::IBar::Inner source;
    source.a = 12;
    aidl::hidl2aidl::test::IBarInner dest = translateIBarInner(source);
    EXPECT_EQ((int32_t)source.a, dest.a);
}
