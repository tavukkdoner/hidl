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

// FIXME: move package root rule here

type packageRoot struct {
    android.ModuleBase
    generatedSourceFiles android.Paths
}

// FIXME: what does this do other than type checking?
// var _ genrule.SourceFileGenerator = (*packageRoot)(nil)

func (r *packageRoot) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	r.generatedSourceFiles = []android.Path{android.PathForModuleGen(ctx, "current.txt")}

	// genDir := android.PathForModuleGen(ctx, "").String()

	// FIXME: how to not duplicate this in args
	output := android.PathForModuleGen(ctx, "current.txt")

	ctx.ModuleBuild(pctx, android.ModuleBuildParams{
		Description: "Interface versioning file.",
		Rule: packageRootRule,
		Output: output,
		Args: map[string]string{
			"Output": output.String(),
		},
	})
}
func (r *packageRoot) DepsMutator(ctx android.BottomUpMutatorContext) {
	// nothing
}
func (r *packageRoot) GeneratedHeaderDirs() android.Paths {
	return []android.Path{}
}
func (r *packageRoot) GeneratedSourceFiles() android.Paths {
	return r.generatedSourceFiles
}

func packageRootFactory() android.Module {
	h := &packageRoot{}
	android.InitAndroidModule(h)
	return h
}
