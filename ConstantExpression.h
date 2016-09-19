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

#ifndef CONSTANT_EXPRESSION_H_

#define CONSTANT_EXPRESSION_H_

#include <android-base/macros.h>
#include <string>
#include "ScalarType.h"
#include "AST.h"
#include "FQName.h"

namespace android {

/**
 * A constant expression is represented by a tree.
 */
struct ConstantExpression {

    enum ConstExprType : int {
        /*
         * If this is a unary / binary / ternary expression,
         * this flag is set if the expression contains operands with
         * an identifier / fully-qualified name.
         */
        kConstExprContainsIdentifiers = 1 << 0,
        /* Flag set when I am a fully-qualified name. */
        kConstExprFQName         = 1 << 1,
        /* Flag set when I am an identifier referring to some local enum. */
        kConstExprIdentifier     = 1 << 2,
        /* Flag set if I am some plain integer literal. */
        kConstExprLiteral        = 1 << 3,
        /* Flag set if I am a unary expression. */
        kConstExprUnary          = 1 << 4,
        /* Flag set if I am a binary expression. */
        kConstExprBinary         = 1 << 5,
        /* Flag set if I am a ternary expression. */
        kConstExprTernary        = 1 << 6
    };

    /* Default constructor. */
    ConstantExpression();
    /* Copy constructor. */
    ConstantExpression(const ConstantExpression& other);
    /* Literals */
    ConstantExpression(const char *value);
    /* Identifier */
    ConstantExpression(const char *id, bool /*ignored*/);
    // /* FQNames */
    // ConstantExpression(AST *ast, FQName *fqName);
    /* binary operations */
    ConstantExpression(const ConstantExpression *value1,
        const char *op, const ConstantExpression* value2);
    /* unary operations */
    ConstantExpression(const char *op, const ConstantExpression *value);
    /* ternary ?: */
    ConstantExpression(const ConstantExpression *cond,
                       const ConstantExpression *trueVal,
                       const ConstantExpression *falseVal);

    static ConstantExpression zero(ScalarType::Kind kind);
    static ConstantExpression one(ScalarType::Kind kind);

    /* Evaluated result in a string form. */
    const char *value() const;
    /* Evaluated result in a string form. */
    const char *cppValue() const;
    /* Evaluated result in a string form. */
    const char *javaValue() const;
    /* Evaluated result in a string form, with given contextual kind. */
    const char *cppValue(ScalarType::Kind castKind) const;
    /* Evaluated result in a string form, with given contextual kind. */
    const char *javaValue(ScalarType::Kind castKind) const;
    /* Original expression with type. */
    const char *description() const;
    /* Return a ConstantExpression that is 1 plus the original. */
    ConstantExpression addOne() const;
    /* Assignment operator. */
    ConstantExpression& operator=(const ConstantExpression& other);

private:
    /* The fully qualified name that refers to some other constant.
     * Only valid if mType & kConstExprFQName */
    FQName mFQName;
    /* The type of the expression. Hints on its original form. */
    ConstExprType mType;
    /* The kind of the result value.
     * Is valid only when !(mType & kConstExprContainsFQName). */
    ScalarType::Kind mValueKind;
    /* The stored result value.
     * Is valid only when !containsIdentifiers(). */
    uint64_t mValue;
    /* The original operator and operands.
     * Is valid only when unary, binary or ternary. */
    std::string mOp;
    const ConstantExpression *mOperand1 = nullptr,
                             *mOperand2 = nullptr,
                             *mOperand3 = nullptr;
    /* The original literal.
     * Is valid only when mType & (kConstExprLiteral | kConstExprIdentifier) */
    std::string mLiteral;
    /*
     * Return the value casted to the given type.
     * First cast it according to mValueKind, then cast it to T.
     * Assumes !containsIdentifiers()
     */
    template <typename T> T cast() const;
    /*
     * Helper function for all cpp/javaValue methods.
     * Assumes !containsIdentifiers().
     * Returns a plain string (without any prefixes or suffixes, just the
     * digits) converted from mValue.
     */
    const char *value0(ScalarType::Kind castKind) const;
    /* Original expression. */
    std::string expr() const;
    bool containsIdentifiers() const;
};

}  // namespace android

#endif  // CONSTANT_EXPRESSION_H_
