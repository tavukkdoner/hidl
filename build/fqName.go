// Copyright (C) 2017 The Android Open Source Project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

package hidl

import (
	"errors"
	"path"
	"regexp"
	"strings"
)

// TODO(b/68824960): parse with libhidl-gen-utils for consistency
type fqName struct {
	// rootComponents []string
	packageComponents []string
	minor string
	major string
}

// See system/tools/hidl/FQName.h
var component = "[a-zA-Z_][a-zA-Z_0-9]*"
var pkg = "(" + component + "(?:[.]" + component + ")*)"
var digits = "([0-9]+)"
var re_package = regexp.MustCompile("^" + pkg + "@" + digits + "." + digits + "_interface$")

func parseFqName(f string) (*fqName, error) {
	matches := re_package.FindAllStringSubmatch(f, 3)

	if matches == nil {
		return nil, errors.New("Poorly formed hal interface name: '" + f + "' must match '" + re_package.String() + "'")
	}

	ret := fqName {
		// rootComponents: strings.Split(root, "."),
		packageComponents: strings.Split(matches[0][1], "."),
		major: matches[0][2],
		minor: matches[0][3],
	}

	// if len(ret.packageComponents) < len(ret.rootComponents) {
	// 	return nil, errors.New("Package for '" + f + "' must contain entire root package '" + root + "' as prefix.")
	// }

	// for i, v := range ret.rootComponents {
	// 	if ret.packageComponents[i] != v {
	// 		return nil, errors.New("Package for '" + f + "' does not contain root package '" + root + "' as prefix.")
	// 	}
	// }

	// ret.packageComponents = ret.packageComponents[len(ret.rootComponents):]

	return &ret, nil
}

func (f *fqName) pkg() string {
	// return strings.Join(append(f.rootComponents, f.packageComponents...), ".")
	return strings.Join(f.packageComponents, ".")
}
func (f *fqName) version() string {
	return f.major + "." + f.minor
}
func (f *fqName) sanitizedVersion() string {
	return "V" + f.major + "_" + f.minor
}
func (f *fqName) string() string {
	return f.pkg() + "@" + f.version()
}
func (f *fqName) sanitizedString() string {
	return f.pkg() + "-V" + f.version() // NOT sanitizedVersion
}

// TODO(b/68828501) get rid of dir and sanitizedDir (and also sanitizedVersion)
func (f *fqName) dir() string {
	// FIXME: just noting here for review that this is different than hidl-gen
	// hidl-gen for android.hardware.foo@1.0 and package root android.hardware
	// will write things out to "foo/1.0/..."
	// instead, we will write things out to "android/hardware/foo/1.0/" because
	// this shouldn't have to care about package roots
	// FIXME: better syntax for joining path + version?
	return path.Join(path.Join(f.packageComponents...), f.version()) + "/" // FIXME: "/" :(
}
func (f *fqName) sanitizedDir() string {
	return path.Join(path.Join(f.packageComponents...), f.sanitizedVersion()) + "/"
}

func (f *fqName) sourcesName() string {
	return f.string() + "_genc++"
}
func (f *fqName) headersName() string {
	return f.string() + "_genc++_headers"
}
func (f *fqName) javaName() string {
	return f.sanitizedString() + "-java"
}
func (f *fqName) javaSourcesName() string {
	return f.sanitizedString() + "-java_gen_java"
}
func (f *fqName) javaConstantsName() string {
	return f.sanitizedString() + "-java-constants"
}
func (f *fqName) javaConstantsSourcesName() string {
	return f.sanitizedString() + "-java-constants_gen_java"
}
func (f *fqName) adapterName() string {
	return f.string() + "-adapter"
}
func (f *fqName) adapterSourcesName() string {
	return f.string() + "-adapter_genc++"
}
func (f *fqName) adapterHelperName() string {
	return f.string() + "-adapter-helper"
}
func (f *fqName) adapterHelperSourcesName() string {
	return f.string() + "-adapter-helper_genc++"
}
func (f *fqName) adapterHelperHeadersName() string {
	return f.string() + "-adapter-helper_genc++_headers"
}