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
	//"sync"

	"android/soong/android"
	"android/soong/cc"
	"android/soong/genrule"

	// "build/blueprint/module_ctx"

	// "github.com/google/blueprint"
)

func init() {
	android.RegisterModuleType("hidl_interface", hidlInterfaceFactory)

	android.PreWorldMutators(func(ctx android.RegisterMutatorsContext) {
		ctx.TopDown("(hidl_interface mutator)", hidlInterfaceMutator).Parallel()
	})
}

type hidlInterface struct {
	android.ModuleBase

	properties struct {
		Root string
		Srcs []string

		Src_interfaces []string

		Gen_java bool // FIXME: default true
		Gen_java_exports bool

		// Don't generate "android.hidl.foo@1.0" C library. Instead
		// only generate the genrules so that this package can be
		// included in libhidltransport.
		Core_interface bool
	}
}

var _ genrule.SourceFileGenerator = (*hidlInterface)(nil)

func hidlInterfaceMutator(mctx android.TopDownMutatorContext) {
	if i, ok := mctx.Module().(*hidlInterface); ok {
		_ = i // FIXME

		// FIXME: export
		type NameProperties struct {
			Name string
		}

		// FIXME: take properties struct from other files? seems weird to dupe:
		// cannot refer to unexported name genrule.generatorProperties, etc...
		type FixMeGeneratorProperties struct {
			Name string
			Tools []string
			Cmd string
			Srcs []string
			Out []string
		}

		name, err := parseFqName(mctx.ModuleName())
		if err != nil {
			panic(err)
		}

		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
			Name: name.sourcesName(),
			Tools: []string{"hidl-gen"},
			Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-sources " + name.string(),
			Srcs: i.properties.Srcs,
			Out: []string{"foo.cpp"},
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
			Name: name.headersName(),
			Tools: []string{"hidl-gen"},
			Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-headers " + name.string(),
			Srcs: i.properties.Srcs,
			Out: []string{"foo.h"},
		})

		// FIXME: unless i.properties.Core_interface
		mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &NameProperties {
			Name: name.string(),
		}, &cc.BaseCompilerProperties {
			Generated_sources: []string{name.sourcesName()},
			Generated_headers: []string{name.headersName()},
		})
	}
}

func (h *hidlInterface) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	// nothing: this library only exists as a placeholder for TopDownMutatorContext CreateModule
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
