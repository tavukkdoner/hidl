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

type hidlHal struct {
	android.ModuleBase

	properties struct {
		Root string
		Hidl_hals []string

		Srcs []string // FIXME: inherit this?
	}
}

// FIXME: what does this do other than type checking?
// var _ genrule.SourceFileGenerator = (*packageRoot)(nil)

func (h *hidlHal) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	// h.generatedSourceFiles = []android.Path{android.PathForModuleGen(ctx, "current.txt")}
}
func (h *hidlHal) DepsMutator(ctx android.BottomUpMutatorContext) {
	// nothing
}
func (h *hidlHal) GeneratedHeaderDirs() android.Paths {
	return []android.Path{}
}
func (h *hidlHal) GeneratedSourceFiles() android.Paths {
	return []android.Path{}
}

func hidlHalFactory() android.Module {
	h := &hidlHal{}
	h.AddProperties(&h.properties)
	android.InitAndroidModule(h)
	return h
}
