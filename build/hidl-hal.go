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
	//"path/filepath"
	//"sort"
	//"strings"
	//"sync"

	"android/soong/android"
	// "android/soong/genrule"

	// "github.com/google/blueprint"
)

type hidlInterface struct {
	android.ModuleBase

	properties struct {
		Root string
		Srcs []string // FIXME: inherit this?

		Src_interfaces []string

		// don't build the library
		Cpp_genrule_only bool

		// Some modules don't support Java. Rather than invoking hidl-gen
		// allow this option. This will do a couple of things:
		// - people will explicitly declare and be told when their interface is Java compatible
		// - java targets can be disabled on modules that don't need them (for efficiency reasons)
		// TODO: Disable_java bool
	}
}

// FIXME: what does this do other than type checking?
// var _ genrule.SourceFileGenerator = (*packageRoot)(nil)

func (h *hidlInterface) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	// FIXME: want to generate multiple targets

	// genrule android.hardware.foo@1.0_genc++
	// genrule android.hardware.foo@1.0_genc++-headers
	// library android.hardware.foo@1.0
	// (unfortunately) android.hardware.foo@1.0_vendor
	// FUTURE:
	// javalib android.hardware.foo-V1-0-java
	// (unfortunately) android.hardware.foo-V1-0-java-static

}
func (h *hidlInterface) DepsMutator(ctx android.BottomUpMutatorContext) {
}
func (h *hidlInterface) GeneratedHeaderDirs() android.Paths {
	return []android.Path{}
}
func (h *hidlInterface) GeneratedSourceFiles() android.Paths {
	return []android.Path{}
}

func hidlInterfaceFactory() android.Module {
	h := &hidlInterface{}
	h.AddProperties(&h.properties)
	android.InitAndroidModule(h)
	return h
}
