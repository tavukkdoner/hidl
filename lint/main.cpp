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
#include <hidl-util/Formatter.h>

#include <algorithm>
#include <vector>

#include "AST.h"
#include "Coordinator.h"
#include "Lint.h"
#include "LintRegistry.h"
#include "Location.h"

using namespace android;

static void usage(const char* me, Formatter& out) {
    out << "Usage: " << me << " ";
    Coordinator::emitOptionsUsageString(out);
    out << " FQNAME...\n\n";

    out << "Process FQNAME, PACKAGE(.SUBPACKAGE)*@[0-9]+.[0-9]+(::TYPE)?, and provide lints.\n\n";

    out.indent();
    out.indent();

    out << "-h: Prints this menu.\n";
    out << "-m: Prints output in machine readable format.\n";
    Coordinator::emitOptionsDetailString(out);

    out.unindent();
    out.unindent();
}

int main(int argc, char** argv) {
    Formatter out(stderr);

    const char* me = argv[0];
    if (argc == 1) {
        usage(me, out);
        out << "ERROR: no fqname specified.\n";
        exit(1);
    }

    bool machineReadable = false;

    Coordinator coordinator;
    coordinator.parseOptions(argc, argv, "hm", [&](int res, char* /* arg */) {
        switch (res) {
            case 'm':
                machineReadable = true;
                break;
            case 'h':
            case '?':
            default: {
                usage(me, out);
                exit(1);
                break;
            }
        }
    });

    argc -= optind;
    argv += optind;

    if (argc == 0) {
        usage(me, out);
        out << "ERROR: no fqname specified.\n";
        exit(1);
    }

    for (int i = 0; i < argc; ++i) {
        const char* arg = argv[i];

        FQName fqName;
        if (!FQName::parse(arg, &fqName)) {
            out << "ERROR: Invalid fully-qualified name as argument: " << arg << ".\n";
            exit(1);
        }

        std::vector<FQName> targets;
        if (fqName.isFullyQualified()) {
            targets.push_back(fqName);
        } else {
            status_t err = coordinator.appendPackageInterfacesToVector(fqName, &targets);
            if (err != OK) {
                out << "ERROR: Could not get sources for: " << arg << ".\n";
                exit(1);
            }
        }

        std::vector<Lint> errors;
        for (const FQName& target : targets) {
            AST* ast = coordinator.parse(target);
            if (ast == nullptr) {
                out << "ERROR: Could not parse " << target.name() << ". Aborting.\n";
                exit(1);
            }

            LintRegistry::get()->runAllLintFunctions(*ast, &errors);
        }

        if (!errors.empty()) {
            if (machineReadable) {
                out << "<lints>\n";
                out.indent();
            } else {
                out << "Lints for: " << fqName.string() << "\n\n";
            }
        }

        std::sort(errors.begin(), errors.end());
        for (const Lint& error : errors) {
            machineReadable ? error.emitMachineReadable(out) : error.emit(out);
        }

        if (!errors.empty() && machineReadable) {
            out.unindent();
            out << "</lints>\n";
        }
    }

    return 0;
}