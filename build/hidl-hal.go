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
	"android/soong/java"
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

	properties struct {
		// Vndk properties for interface library only
		cc.VndkProperties

		Srcs []string

		Roots []string
		Interfaces []string

		// FIXME: Java requires types
		Types []string

		Gen_java bool // FIXME: default true?
		Gen_java_constants bool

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
			// FIXME: show all?, does Soong have a generic way to do this?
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

func processDependencies(interfaces []string) ([]string, []string, error) {
	var dependencies []string
	var javaDependencies []string

	for _,v := range interfaces {
		name, err := parseFqName(v)
		if err != nil {
			return []string{}, []string{}, err
		}
		dependencies = append(dependencies, name.string())
		javaDependencies = append(javaDependencies, name.javaName())
	}

	return dependencies, javaDependencies, nil
}

func hidlGenCommand(lang string, roots []string, name *fqName) string {
	return "$(location hidl-gen) -o $(genDir) -L" + lang + " " +
		strings.Join(wrap("-r", roots, ""), " ") + " " + name.string()
}

func hidlInterfaceMutator(mctx android.TopDownMutatorContext) {
	i, ok := mctx.Module().(*hidlInterface)
	if !ok {
		return
	}

	name, err := parseFqName(mctx.ModuleName())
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

	dependencies, javaDependencies, err := processDependencies(i.properties.Interfaces)
	if (err != nil) {
		panic(err) // FIXME: better error from soong?
	}

	// FIXME: remove this hack. Options:
	// - generate the libs and duplicate the symbols
	// - lookup if dependencies are Core_interfaces
	// - etc..
	cppDependencies := remove("android.hidl.base@1.0", dependencies)
	cppDependencies = remove("android.hidl.manager@1.0", cppDependencies)

	shouldGenerateLibrary := !i.properties.Core_interface
	shouldGenerateJava := i.properties.Gen_java
	shouldGenerateJavaConstants := i.properties.Gen_java_constants

	var libraryIfExists []string
	if shouldGenerateLibrary {
		libraryIfExists = []string{name.string()}
	}

	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
		Name: name.sourcesName(),
	}, &genrule.GeneratorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-sources", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genrule.GenRuleProperties {
		Out: concat(wrap(name.dir(), interfaces, "All.cpp"),
					wrap(name.dir(), types, ".cpp")),
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
		Name: name.headersName(),
	}, &genrule.GeneratorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-headers", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genrule.GenRuleProperties {
		Out: concat(wrap(name.dir() + "I", interfaces, ".h"),
					wrap(name.dir() + "Bs", interfaces, ".h"),
					wrap(name.dir() + "BnHw", interfaces, ".h"),
					wrap(name.dir() + "BpHw", interfaces, ".h"),
					wrap(name.dir() + "IHw", interfaces, ".h"),
					wrap(name.dir(), types, ".h"),
					wrap(name.dir() + "hw", types, ".h")),
	})

	if shouldGenerateLibrary {
		mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &android.NameProperties {
			Name: name.string(),
		}, &cc.VendorProperties {
			Vendor_available: True(),
		}, &android.DefaultsProperties {
			Defaults: []string{"hidl-module-defaults"},
		}, &cc.BaseCompilerProperties {
			Generated_sources: []string{name.sourcesName()},
			Generated_headers: []string{name.headersName()},
		}, &cc.BaseLinkerProperties {
			Shared_libs: concat(cppDependencies, []string{
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"liblog",
				"libutils",
				"libcutils",
			}),
			Export_shared_lib_headers: concat(cppDependencies, []string{
				"libhidlbase",
				"libhidltransport",
				"libhwbinder",
				"libutils",
			}),
			Export_generated_headers: []string{name.headersName()},
		}, &i.properties.VndkProperties)
	}

	if shouldGenerateJava {
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
			Name: name.javaSourcesName(),
		}, &genrule.GeneratorProperties {
			Tools: []string{"hidl-gen"},
			Cmd: hidlGenCommand("java", i.properties.Roots, name),
			Srcs: i.properties.Srcs,
		}, &genrule.GenRuleProperties {
			Out: concat(wrap(name.sanitizedDir() + "I", interfaces, ".java"),
						wrap(name.sanitizedDir(), i.properties.Types, ".java")),
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(java.LibraryFactory(true)), &android.NameProperties {
			Name: name.javaName(),
		}, &android.DefaultsProperties {
			Defaults: []string{"hidl-java-module-defaults"},
		}, &java.CompilerProperties {
			No_framework_libs: True(),
			Srcs: []string{":" + name.javaSourcesName()},
			Libs: append(javaDependencies, "hwbinder"),
		})
	}

	if shouldGenerateJavaConstants {
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
			Name: name.javaConstantsSourcesName(),
		}, &genrule.GeneratorProperties {
			Tools: []string{"hidl-gen"},
			Cmd: hidlGenCommand("java-constants", i.properties.Roots, name),
			Srcs: i.properties.Srcs,
		}, &genrule.GenRuleProperties {
			Out: []string{"Constants.java"},
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(java.LibraryFactory(true)), &android.NameProperties {
			Name: name.javaConstantsName(),
		}, &android.DefaultsProperties {
			Defaults: []string{"hidl-java-module-defaults"},
		}, &java.CompilerProperties {
			No_framework_libs: True(),
			Srcs: []string{":" + name.javaConstantsSourcesName()},
		})
	}

	// FIXME java constants

	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
		Name: name.adapterHelperSourcesName(),
	}, &genrule.GeneratorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-sources", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genrule.GenRuleProperties {
		Out: wrap(name.dir() + "A", concat(interfaces, types), ".cpp"),
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
		Name: name.adapterHelperHeadersName(),
	}, &genrule.GeneratorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-headers", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genrule.GenRuleProperties {
		Out: wrap(name.dir() + "A", concat(interfaces, types), ".h"),
	})

	mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &android.NameProperties {
		Name: name.adapterHelperName(),
	}, &cc.VendorProperties {
		Vendor_available: True(),
	}, &android.DefaultsProperties {
		Defaults: []string{"hidl-module-defaults"},
	}, &cc.BaseCompilerProperties {
		Generated_sources: []string{name.adapterHelperSourcesName()},
		Generated_headers: []string{name.adapterHelperHeadersName()},
	}, &cc.BaseLinkerProperties {
		Shared_libs: concat([]string{ // FIXME: prune these
			"libhidlbase",
			"libhidltransport",
			"libhwbinder",
			"liblog",
			"libutils",
			"libcutils",
			"libhidladapter",
			// FIXME: add depencies from other libs
		}, wrap("", dependencies, "-adapter-helper"), cppDependencies, libraryIfExists),
		Export_shared_lib_headers: concat([]string{
			"libhidlbase",
			"libhidltransport",
			"libhwbinder",
			"libutils",
			"libhidladapter",
		}, wrap("", dependencies, "-adapter-helper"), cppDependencies, libraryIfExists),
		Export_generated_headers: []string{name.adapterHelperHeadersName()},
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &android.NameProperties {
		Name: name.adapterSourcesName(),
	}, &genrule.GeneratorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-main", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genrule.GenRuleProperties {
		Out: []string{"main.cpp"},
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(cc.TestFactory), &android.NameProperties {
		Name: name.adapterName(),
	}, &cc.BaseCompilerProperties {
		Generated_sources: []string{name.adapterSourcesName()},
	}, &cc.BaseLinkerProperties {
		Shared_libs: concat([]string{ // FIXME: prune these
			"libhidladapter",
			"libhidlbase",
			"libhidltransport",
			"libutils",
			name.adapterHelperName(),
		}, libraryIfExists),
	})
}

func (h *hidlInterface) GenerateAndroidBuildActions(ctx android.ModuleContext) {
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
