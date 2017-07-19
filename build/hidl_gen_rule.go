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
// modify the genrule during phases after dependencies can be added. Perhaps one day,
// the introduction of an immutable load hook phase which can only create modules could
// render this strategy useless, but as we are the initial user of CreateModule, doing
// things this way is the only option.

import (
	"android/soong/android"
	"android/soong/genrule"
)

// WIP: I don't like this road

var hidlVerboseBuild = false

// NOTE: this is not added as "hidl_generator" available in Android.bp files, for instance,
// because it should only ever be created by CreateModule.

type hidlGenerator struct {
	android.ModuleBase

	properties struct {
		// fqName this is generating for
		Interface string

		// -L in hidl-gen
		Language string

		// List of .hal files which compose this interface.
		Srcs []string

		// List of hal interface packages that this library depends on.
		Interfaces []string

		// List of out files to create
		Generated_headers []string

		// List of out files to create
		Generated_sources []string
	}
}

var _ genrule.SourceFileGenerator = (*hidlGenerator)(nil)

func generate(g *hidlGenerator) string {
	cmd := "$(location hidl-gen) -o $(genDir)"
	if hidlVerboseBuild {
		cmd += " -v"
	}
	cmd += " -L" + g.properties.Language
	// FIXME: get dependencies from roots
	cmd += " " + g.properties.Interface
	return cmd
}

func (g *hidlGenerator) GenerateAndroidBuildActions(ctx android.ModuleContext) {
}
func (g *hidlGenerator) DepsMutator(ctx android.BottomUpMutatorContext) {
	// FIXME: add deps mutator
}
func (g *hidlGenerator) GeneratedHeaderDirs() android.Paths {
	// FIXME: return g.properties.Generated_headers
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
