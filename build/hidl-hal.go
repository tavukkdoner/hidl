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
	"strings"

	"android/soong/android"
	"android/soong/cc"
	// "android/soong/java"
	"android/soong/genrule"
)

func init() {
	android.RegisterModuleType("hidl_interface", hidlInterfaceFactory)

	android.PreWorldMutators(func(ctx android.RegisterMutatorsContext) {
		ctx.TopDown("(hidl_interface mutator)", hidlInterfaceMutator).Parallel()
	})
}

type hidlInterface struct {
	android.ModuleBase

	// Vndk properties for interface library only
	cc.VndkProperties

	properties struct {
		Root string
		Srcs []string

		Src_interfaces []string

		Gen_java bool
		Gen_java_exports bool

		// Don't generate "android.hidl.foo@1.0" C library. Instead
		// only generate the genrules so that this package can be
		// included in libhidltransport.
		Core_interface bool
	}
}

var _ genrule.SourceFileGenerator = (*hidlInterface)(nil)

func processSources(srcs []string) ([]string, []string, error) {
	var interfaces []string
	// hidl-gen only supports types.hal, but don't assume that here
	var types []string

	for _, v := range srcs {
		if !strings.HasSuffix(v, ".hal") {
			// FIXME: show all?
			return []string{}, []string{}, errors.New("Source not hal: " + v)
		}

		name := strings.TrimSuffix(v, ".hal")

		if strings.HasPrefix(name, "I") {
			baseName := strings.TrimPrefix(name, "I")
			interfaces = append(interfaces, baseName)
		} else {
			types = append(types, name)
		}
	}

	return interfaces, types, nil
}

// wrap(a, p, s) = [p + v + s for v in b]
func wrap(strs []string, prefix string, suffix string) []string {
	ret := make([]string, len(strs))
	for i, v := range strs {
		ret[i] = prefix + v + suffix
	}
	return ret
}

// concat(a...) = sum((i for i in a), [])
func concat(sstrs ...[]string) []string {
	var ret []string
	for _, v := range sstrs {
		ret = append(ret, v...)
	}
	return ret
}

// FIXME: better way?
func True() *bool {
	b := true
	return &b
}

func hidlInterfaceMutator(mctx android.TopDownMutatorContext) {
	i, ok := mctx.Module().(*hidlInterface)
	if !ok {
		return
	}

	// FIXME: get from export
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

	name, err := parseFqName(mctx.ModuleName(), i.properties.Root)
	if err != nil {
		panic(err) // FIXME: better error from soong?
	}

	interfaces, types, err := processSources(i.properties.Srcs)
	if err != nil {
		panic(err) // FIXME: better error from soong?
	}

	if len(interfaces) == 0 && len(types) == 0 {
		panic("No sources provided.") // FIXME: better error from soong?
	}

	isTypesOnly := len(interfaces) == 0
	shouldGenerateAdapters := !isTypesOnly

	// FIXME: package paths

	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
		Name: name.sourcesName(),
		Tools: []string{"hidl-gen"},
		Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-sources " + name.string(),
		Srcs: i.properties.Srcs,
		Out: concat(wrap(interfaces, name.dir(), "All.cpp"), wrap(types, name.dir(), ".cpp")),
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
		Name: name.headersName(),
		Tools: []string{"hidl-gen"},
		Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-headers " + name.string(),
		Srcs: i.properties.Srcs,
		Out: concat(wrap(interfaces, name.dir() + "I", ".h"),
					wrap(interfaces, name.dir() + "Bs", ".h"),
					wrap(interfaces, name.dir() + "BnHw", ".h"),
					wrap(interfaces, name.dir() + "BpHw", ".h"),
					wrap(interfaces, name.dir() + "IHw", ".h"),
					wrap(types, name.dir(), ".h"),
					wrap(types, name.dir() + "hw", ".h")),
	})

	if !i.properties.Core_interface {
		mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &NameProperties {
			Name: name.string(),
		}, &cc.VendorProperties {
			Vendor_available: True(),
		}, &cc.BaseCompilerProperties {
			Generated_sources: []string{name.sourcesName()},
			Generated_headers: []string{name.headersName()},
		}, &cc.BaseLinkerProperties {
			Shared_libs: []string{
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"liblog",
				"libutils",
				"libcutils",
			},
			Export_shared_lib_headers: []string{
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"libutils",
			},
		})
		// }, &i.Vndk) // FIXME: doesn't work
	}

	// mctx.CreateModule(android.ModuleFactoryAdaptor(java.LibraryFactory), &NameProperties {
	// 	Name: name.string(),
	// })

	if shouldGenerateAdapters {
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
			Name: name.adapterHelperSourcesName(),
			Tools: []string{"hidl-gen"},
			Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-adapter-sources " + name.string(),
			Srcs: i.properties.Srcs,
			Out: wrap(interfaces, name.dir() + "A", ".cpp"),
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &FixMeGeneratorProperties {
			Name: name.adapterHelperHeadersName(),
			Tools: []string{"hidl-gen"},
			Cmd: "$(location hidl-gen) -o $(genDir) -Lc++-adapter-headers " + name.string(),
			Srcs: i.properties.Srcs,
			Out: wrap(interfaces, name.dir() + "A", ".h"),
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &NameProperties {
			Name: name.adapterHelperName(),
		}, &cc.VendorProperties {
			Vendor_available: True(),
		}, &cc.BaseCompilerProperties {
			Generated_sources: []string{name.sourcesName()},
			Generated_headers: []string{name.headersName()},
		}, &cc.BaseLinkerProperties {
			Shared_libs: []string{ // FIXME: prune these
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"liblog",
				"libutils",
				"libcutils",
				"libhidladapter",
			},
			Export_shared_lib_headers: []string{
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"libutils",
				"libhidladapter",
			},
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
