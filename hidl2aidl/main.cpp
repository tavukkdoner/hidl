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

#include <android-base/logging.h>
#include <hidl-util/FQName.h>
#include <hidl-util/Formatter.h>

#include <algorithm>
#include <iostream>
#include <vector>

#include "AST.h"
#include "AidlHelper.h"
#include "Coordinator.h"

using namespace android;

static void usage(const char* me) {
    Formatter out(stderr);

    out << "Usage: " << me << " [-o <output path>] ";
    Coordinator::emitOptionsUsageString(out);
    out << " FQNAME...\n\n";

    out << "Converts FQNAME, PACKAGE(.SUBPACKAGE)*@[0-9]+.[0-9]+(::TYPE)? to an aidl "
           "equivalent.\n\n";

    out.indent();
    out.indent();

    out << "-o <output path>: Location to output files.\n";
    out << "-h: Prints this menu.\n";
    Coordinator::emitOptionsDetailString(out);

    out.unindent();
    out.unindent();
}

// assumption lhs.name() == rhs.name() && lhs.package() == rhs.package()
static const FQName& getNewerFQName(const FQName& lhs, const FQName& rhs) {
    CHECK(lhs.package() == rhs.package());
    CHECK(lhs.name() == rhs.name());

    if (lhs.getPackageMajorVersion() > rhs.getPackageMajorVersion()) return lhs;
    if (lhs.getPackageMajorVersion() < rhs.getPackageMajorVersion()) return rhs;

    if (lhs.getPackageMinorVersion() > rhs.getPackageMinorVersion()) return lhs;
    return rhs;
}

// This is inefficient.
// If similar FQName is not found, the same one is returned
static FQName getSimilarFQNameFromList(const FQName& fqName, const std::vector<FQName>& list) {
    FQName currentCandidate = fqName;
    bool found = false;
    for (const FQName& current : list) {
        if (current.package() == currentCandidate.package() &&
            current.name() == currentCandidate.name()) {
            // Prioritize elements in the list over the provided fqName
            currentCandidate = found ? getNewerFQName(current, currentCandidate) : current;
            found = true;
        }
    }

    return currentCandidate;
}

int main(int argc, char** argv) {
    const char* me = argv[0];
    if (argc == 1) {
        usage(me);
        std::cerr << "ERROR: no fqname specified." << std::endl;
        exit(1);
    }

    Coordinator coordinator;
    std::string outputPath;
    coordinator.parseOptions(argc, argv, "ho:", [&](int res, char* arg) {
        switch (res) {
            case 'o': {
                if (!outputPath.empty()) {
                    fprintf(stderr, "ERROR: -o <output path> can only be specified once.\n");
                    exit(1);
                }
                outputPath = arg;
                break;
            }
            case 'h':
            case '?':
            default: {
                usage(me);
                exit(1);
                break;
            }
        }
    });

    if (outputPath.back() != '/') {
        outputPath += "/";
    }
    coordinator.setOutputPath(outputPath);

    argc -= optind;
    argv += optind;

    if (argc == 0) {
        usage(me);
        std::cerr << "ERROR: no fqname specified." << std::endl;
        exit(1);
    }

    for (int i = 0; i < argc; ++i) {
        const char* arg = argv[i];

        FQName fqName;
        if (!FQName::parse(arg, &fqName)) {
            std::cerr << "ERROR: Invalid fully-qualified name as argument: " << arg << "."
                      << std::endl;
            exit(1);
        }

        std::vector<FQName> targets;
        FQName currentFqName(fqName);
        while (true) {
            if (!coordinator.packageExists(currentFqName)) {
                if (currentFqName == fqName) {
                    std::cerr << "ERROR: Could not get sources for: " << arg << "." << std::endl;
                    exit(1);
                }

                break;
            }

            std::vector<FQName> newTargets;
            status_t err = coordinator.appendPackageInterfacesToVector(currentFqName, &newTargets);
            if (err != OK) {
                break;
            }

            for (const FQName& target : newTargets) {
                if (target.name() == "types") {
                    // always push types.hal since they can have types used in any interface
                    // there
                    targets.push_back(target);
                    continue;
                }

                const FQName& present = getSimilarFQNameFromList(target, targets);
                if (present == target) {
                    // Either there is a interface with the same name/version in targets or it
                    // doesn't exist
                    if (std::find(targets.begin(), targets.end(), target) == targets.end()) {
                        // doesn't exist
                        targets.push_back(target);
                    }

                    continue;
                }

                // Another interface with the same name found
                if (target == getNewerFQName(target, present)) {
                    // target is newer
                    targets.erase(std::find(targets.begin(), targets.end(), present));
                    targets.push_back(target);
                }
            }

            currentFqName = currentFqName.upRev();
        }

        if (fqName.isFullyQualified()) {
            // Ensure that this fqName exists in the list.
            // If not then there is a more recent version
            if (std::find(targets.begin(), targets.end(), fqName) == targets.end()) {
                // Not found. Error.
                std::cerr << "ERROR: A newer minor version of " << fqName.string()
                          << " exists. Compile that instead." << std::endl;
                exit(1);
            } else {
                targets.clear();
                targets.push_back(fqName);
            }
        }

        for (const FQName& target : targets) {
            AST* ast = coordinator.parse(target);
            if (ast == nullptr) {
                std::cerr << "ERROR: Could not parse " << target.name() << ". Aborting."
                          << std::endl;
                exit(1);
            }

            const Interface* iface = ast->getInterface();
            if (iface) {
                AidlHelper::emitAidl(*iface, coordinator);
            } else {
                // Since the types are added from the lowest version up, the oldest types will be
                // emitted first. The newer types will be emitted after, overwriting the old ones.
                AidlHelper::emitAidl(ast->getRootScope(), coordinator);
            }
        }
    }

    return 0;
}
