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

#include <hidl-util/FQName.h>

#include "AST.h"
#include "DocComment.h"
#include "Interface.h"
#include "Method.h"

namespace android {

void AST::generateFormattedHal(Formatter& out) const {
    if (mHeader != nullptr) {
        mHeader->emit(out, CommentType::MULTILINE);
        out << "\n";
    }

    out << "package " << mPackage.string() << ";\n\n";

    bool printedImport = false;
    for (const ImportStatement& import : mImportStatements) {
        if (import.fqName != gIBaseFqName) {
            out << "import " << import.fqName.getRelativeFQName(mPackage) << ";\n";
            printedImport = true;
        }
    }
    if (printedImport) out << "\n";

    if (AST::isInterface()) {
        mRootScope.getInterface()->emitHalDefinition(out);
    } else {
        // For types.hal
        for (const Type* t : mRootScope.getDefinedTypes()) {
            t->emitHalDefinition(out);
        }
    }
}
}  // namespace android
