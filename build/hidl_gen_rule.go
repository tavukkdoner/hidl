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

// This exists because no dependencies are allowed during load hooks. Instead, we will
// modify the genrule during phases after dependencies can be added.

import (
	"github.com/google/blueprint"

	"android/soong/android"
	"android/soong/genrule"
)

// NOTE: this is not added as "hidl_generator" available in Android.bp files, for instance,
// because it should only ever be created by CreateModule.

var (
	pctx = android.NewPackageContext("android/hidl")

	generate = pctx.AndroidStaticRule("run-hidl-gen",
		blueprint.RuleParams{
			Command:     `hidl-gen -jar -o $out -L $language $roots $interface`,
			CommandDeps: []string{"hidl-gen"},
		},
		"language", "interface", "roots")
)

type hidlGeneratorProperties struct {
	// fqName this is generating for
	Interface string

	// -L in hidl-gen
	Language string

	// List of .hal files which compose this interface.
	Srcs []string

	// List of hal interface packages that this library depends on.
	Interfaces []string

	// List of out files to create
	Generated_sources []string
	Gen_headers bool
}

type hidlGenerator struct {
	android.ModuleBase
	properties hidlGeneratorProperties
}

var _ genrule.SourceFileGenerator = (*hidlGenerator)(nil)

func (g *hidlGenerator) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	ctx.Build(pctx, android.BuildParams{
		Rule:        generate,
		Description: "generate",
		Outputs:      android.WritablePaths{}, // FIXME
		Inputs:      android.PathsForSource(ctx, g.properties.Srcs),
		Args: map[string]string{
			"language":    g.properties.Language,
			"interface": g.properties.Interface,
			// "roots": TODO
			// "out":       android.PathForModuleOut(ctx, "asdf", "fdsa").String(),
		},
	})
}
func (g *hidlGenerator) DepsMutator(ctx android.BottomUpMutatorContext) {
	// FIXME: add deps mutator
}
func (g *hidlGenerator) GeneratedHeaderDirs() android.Paths {
	return android.Paths{}
}
func (g *hidlGenerator) GeneratedSourceFiles() android.Paths {
	// FIXME: return g.properties.Generated_sources
	return android.Paths{}
}

func hidlGeneratorFactory() android.Module {
	i := &hidlGenerator{}
	i.AddProperties(&i.properties)
	android.InitAndroidModule(i)
	return i
}
