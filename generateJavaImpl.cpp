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

#include "AST.h"
#include "Interface.h"
#include "Method.h"

namespace android {
void AST::generateJavaStubImplMethod(Formatter& out, const Method* method) const {
    // ignore HIDL reserved methods -- implemented in IFoo already.
    if (method->isHidlReserved()) {
        return;
    }

    method->generateJavaSignature(out);

    out << " {\n";

    out.indent();
    out << "// TODO implement\n";

    const NamedReference<Type>* elidedReturn = method->canElideCallback();

    if (elidedReturn != nullptr) {
        out << "return new " << elidedReturn->type().getJavaTypeClass() << "();\n";
    }

    out.unindent();

    out << "}\n\n";

    return;
}

void AST::generateJavaImpl(Formatter& out) const {
    // FIXME: needed?
    // if (!AST::isInterface()) {
    //     // types.hal does not get a stub header.
    //     return;
    // }

    const Interface* iface = mRootScope.getInterface();
    const std::string baseName = iface->getBaseName();

    out << "// FIXME: your file license if you have one\n\n";
    out << "// FIXME: add package information\n\n";

    out << "import " << mPackage.javaPackage() << "." << iface->localName() << ";\n\n";

    out.setNamespace(mPackage.javaPackage() + ".");

    out << "class " << baseName << " extends " << iface->localName() << ".Stub"
        << " {\n";

    out.indent([&] {
        // FIXME: Create a version of this for Java. Right now adds cpp comments
        generateMethods(out, [&](const Method* method, const Interface*) {
            generateJavaStubImplMethod(out, method);
        });
    });

    out << "}\n";
}
}  // namespace android
