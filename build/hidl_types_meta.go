// Copyright (C) 2021 The Android Open Source Project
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
	"fmt"

	"github.com/google/blueprint"
	"github.com/google/blueprint/proptools"

	"android/soong/android"
	"android/soong/genrule"
)

func init() {
	android.RegisterModuleType("hidl_types_meta", hidlTypesMetaFactory)
}

type hidlTypesMeta struct {
	android.ModuleBase

	properties hidlTypesMetaProperties
	output     android.OutputPath
}

type hidlTypesMetaProperties struct {
	// Path to original json file
	Src string

	// Set the name of the output. Defaults to <module_name>.vhal.json.
	Stem *string
}

func hidlTypesMetaFactory() android.Module {
	module := &hidlTypesMeta{}
	module.AddProperties(&module.properties)
	android.InitAndroidArchModule(module, android.DeviceSupported, android.MultilibFirst)
	return module
}

type vhalJsonDep struct {
	blueprint.BaseDependencyTag
	kind string
}

func (v *hidlTypesMeta) DepsMutator(ctx android.BottomUpMutatorContext) {
	ctx.AddDependency(ctx.Module(), nil, v.properties.Src)
}

func (v *hidlTypesMeta) installFileName() string {
	return proptools.StringDefault(v.properties.Stem, v.BaseModuleName() + ".json")
}

func (v *hidlTypesMeta) GenerateAndroidBuildActions(ctx android.ModuleContext) {

	v.output = android.PathForOutput(ctx, v.installFileName())
	builder := android.NewRuleBuilder(pctx, ctx)

	ctx.VisitDirectDeps(func(dep android.Module) {
		depName := ctx.OtherModuleName(dep)
		if genRule, ok := dep.(genrule.SourceFileGenerator); ok {
			for _, path := range genRule.GeneratedSourceFiles() {
				builder.Command().
				Text("cp").
				Input(path).
				Output(v.output)
			}
		} else {
			ctx.ModuleErrorf("module %q is not a gensrcs or genrule", depName)
		}
	})
	builder.Build("hidlTypesMeta", fmt.Sprintf("hidlTypesMeta %s", ctx.ModuleName()))
}

var _ android.AndroidMkEntriesProvider = (*hidlTypesMeta)(nil)

// Implements android.AndroidMkEntriesProvider
func (v *hidlTypesMeta) AndroidMkEntries() []android.AndroidMkEntries {
	return []android.AndroidMkEntries{android.AndroidMkEntries{
		Class:      "ETC",
		OutputFile: android.OptionalPathForPath(v.output),
		ExtraEntries: []android.AndroidMkExtraEntriesFunc{
			func(ctx android.AndroidMkExtraEntriesContext, entries *android.AndroidMkEntries) {
				entries.SetString("LOCAL_MODULE_PATH", "${PRODUCT_OUT}")
				entries.SetString("LOCAL_INSTALLED_MODULE_STEM", v.installFileName())
			},
		},
	}}
}

func (v *hidlTypesMeta) OutputPath() android.Path {
	return v.output
}

func (v *hidlTypesMeta) SignedOutputPath() android.Path {
	return v.OutputPath() // hidlTypesMeta is always signed
}

var _ android.OutputFileProducer = (*hidlTypesMeta)(nil)

// Implements android.OutputFileProducer
func (v *hidlTypesMeta) OutputFiles(tag string) (android.Paths, error) {
	if tag == "" {
		return []android.Path{v.output}, nil
	}
	return nil, fmt.Errorf("unsupported module reference tag %q", tag)
}
