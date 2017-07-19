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
	"regexp"
	"strings"
)

// TODO(b/68824960): parse with libhidl-gen-utils for consistency
type fqName struct {
	packageComponents []string
	minor string
	major string
}

// See system/tools/hidl/FQName.h
func capture(s string) string {
	return "(" + s + ")"
}

var component = "[a-zA-Z_][a-zA-Z_0-9]*"
var path = "(" + component + "(?:[.]" + component + ")*)"
var digits = "([0-9]+)"
var re_package = regexp.MustCompile("^" + path + "@" + digits + "." + digits + "_interface$")

func parseFqName(f string) (*fqName, error) {
	matches := re_package.FindAllStringSubmatch(f, 3)

	if matches == nil {
		return nil, errors.New("Poorly formed hal interface name: '" + f + "' must match '" + re_package.String() + "'")
	}

	return &fqName {
		packageComponents: strings.Split(matches[0][1], "."),
		minor: matches[0][2],
		major: matches[0][3],
	}, nil
}

func (f *fqName) pkg() string {
	return strings.Join(f.packageComponents, ".")
}
func (f *fqName) version() string {
	return f.major + "." + f.minor
}
func (f *fqName) string() string {
	return f.pkg() + "@" + f.version()
}
func (f *fqName) sanitizedString() string {
	return f.pkg() + "-V" + f.version()
}

func (f *fqName) sourcesName() string {
	return f.string() + "_genc++"
}
func (f *fqName) headersName() string {
	return f.sourcesName() + "_headers"
}