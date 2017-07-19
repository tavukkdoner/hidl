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
	"strings"

	"github.com/google/blueprint/proptools"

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
		// Vndk properties for interface library only.
		cc.VndkProperties

		// List of .hal files which compose this interface.
		Srcs []string

		// List of hal interface packages that this library depends on.
		Interfaces []string

		Roots []string // FIXME: add hidl_package_root object

		// List of non-TypeDef types declared in types.hal.
		Types []string

		// Whether to generate the Java library stubs.
		// Default: true
		Gen_java *bool

		// Whether to generate a Java library containing constants
		// expressed by @export annotations in the hal files.
		Gen_java_constants bool

		// Don't generate "android.hidl.foo@1.0" C library. Instead
		// only generate the genrules so that this package can be
		// included in libhidltransport.
		Core_interface bool
	}
}

var _ genrule.SourceFileGenerator = (*hidlInterface)(nil)

func processSources(mctx android.TopDownMutatorContext, srcs []string) ([]string, []string, bool) {
	var interfaces []string
	var types []string // hidl-gen only supports types.hal, but don't assume that here

	hasError := false

	for _, v := range srcs {
		if !strings.HasSuffix(v, ".hal") {
			mctx.PropertyErrorf("srcs", "Source must be a .hal file: " + v)
			hasError = true
			continue
		}

		name := strings.TrimSuffix(v, ".hal")

		if strings.HasPrefix(name, "I") {
			baseName := strings.TrimPrefix(name, "I")
			interfaces = append(interfaces, baseName)
		} else {
			types = append(types, name)
		}
	}

	return interfaces, types, !hasError
}

func processDependencies(mctx android.TopDownMutatorContext, interfaces []string) ([]string, []string, bool) {
	var dependencies []string
	var javaDependencies []string

	hasError := false

	for _,v := range interfaces {
		name, err := parseFqName(v)
		if err != nil {
			mctx.PropertyErrorf("interfaces", err.Error())
			hasError = true
			continue
		}
		dependencies = append(dependencies, name.string())
		javaDependencies = append(javaDependencies, name.javaName())
	}

	return dependencies, javaDependencies, !hasError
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

	name, err := parseFqName(i.ModuleBase.Name())
	if err != nil {
		mctx.PropertyErrorf("name", err.Error())
		return
	}

	interfaces, types, ok := processSources(mctx, i.properties.Srcs)
	if !ok {
		return // prints error in function
	}

	if len(interfaces) == 0 && len(types) == 0 {
		mctx.PropertyErrorf("srcs", "No sources provided.")
		return
	}

	dependencies, javaDependencies, ok := processDependencies(mctx, i.properties.Interfaces)
	if !ok {
		return // prints error in function
	}

	// FIXME: remove this hack by "setting up dependencies in an earlier pass"
	cppDependencies := remove("android.hidl.base@1.0", dependencies)
	cppDependencies = remove("android.hidl.manager@1.0", cppDependencies)

	shouldGenerateLibrary := !i.properties.Core_interface
	// explicitly true if not specified to give early warning to devs
	shouldGenerateJava := i.properties.Gen_java == nil || *i.properties.Gen_java
	shouldGenerateJavaConstants := i.properties.Gen_java_constants

	var libraryIfExists []string
	if shouldGenerateLibrary {
		libraryIfExists = []string{name.string()}
	}

	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
		Name: name.sourcesName(),
	}, &generatorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-sources", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genRuleProperties {
		Out: concat(wrap(name.dir(), interfaces, "All.cpp"),
					wrap(name.dir(), types, ".cpp")),
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
		Name: name.headersName(),
	}, &generatorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-headers", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genRuleProperties {
		Out: concat(wrap(name.dir() + "I", interfaces, ".h"),
					wrap(name.dir() + "Bs", interfaces, ".h"),
					wrap(name.dir() + "BnHw", interfaces, ".h"),
					wrap(name.dir() + "BpHw", interfaces, ".h"),
					wrap(name.dir() + "IHw", interfaces, ".h"),
					wrap(name.dir(), types, ".h"),
					wrap(name.dir() + "hw", types, ".h")),
	})

	if shouldGenerateLibrary {
		mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &nameProperties {
			Name: name.string(),
		}, &cc.VendorProperties {
			Vendor_available: proptools.BoolPtr(true),
		}, &defaultProperties {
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
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
			Name: name.javaSourcesName(),
		}, &generatorProperties {
			Tools: []string{"hidl-gen"},
			Cmd: hidlGenCommand("java", i.properties.Roots, name),
			Srcs: i.properties.Srcs,
		}, &genRuleProperties {
			Out: concat(wrap(name.sanitizedDir() + "I", interfaces, ".java"),
						wrap(name.sanitizedDir(), i.properties.Types, ".java")),
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(java.LibraryFactory(true)), &nameProperties {
			Name: name.javaName(),
		}, &defaultProperties {
			Defaults: []string{"hidl-java-module-defaults"},
		}, &java.CompilerProperties {
			No_framework_libs: proptools.BoolPtr(true),
			Srcs: []string{":" + name.javaSourcesName()},
			Libs: append(javaDependencies, "hwbinder"),
		})
	}

	if shouldGenerateJavaConstants {
		mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
			Name: name.javaConstantsSourcesName(),
		}, &generatorProperties {
			Tools: []string{"hidl-gen"},
			Cmd: hidlGenCommand("java-constants", i.properties.Roots, name),
			Srcs: i.properties.Srcs,
		}, &genRuleProperties {
			Out: []string{"Constants.java"},
		})
		mctx.CreateModule(android.ModuleFactoryAdaptor(java.LibraryFactory(true)), &nameProperties {
			Name: name.javaConstantsName(),
		}, &defaultProperties {
			Defaults: []string{"hidl-java-module-defaults"},
		}, &java.CompilerProperties {
			No_framework_libs: proptools.BoolPtr(true),
			Srcs: []string{":" + name.javaConstantsSourcesName()},
		})
	}

	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
		Name: name.adapterHelperSourcesName(),
	}, &generatorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-sources", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genRuleProperties {
		Out: wrap(name.dir() + "A", concat(interfaces, types), ".cpp"),
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
		Name: name.adapterHelperHeadersName(),
	}, &generatorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-headers", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genRuleProperties {
		Out: wrap(name.dir() + "A", concat(interfaces, types), ".h"),
	})

	mctx.CreateModule(android.ModuleFactoryAdaptor(cc.LibraryFactory), &nameProperties {
		Name: name.adapterHelperName(),
	}, &cc.VendorProperties {
		Vendor_available: proptools.BoolPtr(true),
	}, &defaultProperties {
		Defaults: []string{"hidl-module-defaults"},
	}, &cc.BaseCompilerProperties {
		Generated_sources: []string{name.adapterHelperSourcesName()},
		Generated_headers: []string{name.adapterHelperHeadersName()},
	}, &cc.BaseLinkerProperties {
		Shared_libs: concat([]string{
			"libhidlbase",
			"libhidltransport",
			"libutils",
			"libhidladapter",
		}, wrap("", dependencies, "-adapter-helper"), cppDependencies, libraryIfExists),
		Export_shared_lib_headers: concat([]string{
			"libhidlbase",
			"libhidltransport",
			"libhidladapter",
		}, wrap("", dependencies, "-adapter-helper"), cppDependencies, libraryIfExists),
		Export_generated_headers: []string{name.adapterHelperHeadersName()},
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(genrule.GenRuleFactory), &nameProperties {
		Name: name.adapterSourcesName(),
	}, &generatorProperties {
		Tools: []string{"hidl-gen"},
		Cmd: hidlGenCommand("c++-adapter-main", i.properties.Roots, name),
		Srcs: i.properties.Srcs,
	}, &genRuleProperties {
		Out: []string{"main.cpp"},
	})
	mctx.CreateModule(android.ModuleFactoryAdaptor(cc.TestFactory), &nameProperties {
		Name: name.adapterName(),
	}, &cc.BaseCompilerProperties {
		Generated_sources: []string{name.adapterSourcesName()},
	}, &cc.BaseLinkerProperties {
		Shared_libs: concat([]string{
			"libhidladapter",
			"libhidlbase",
			"libhidltransport",
			"libutils",
			name.adapterHelperName(),
		}, libraryIfExists),
	})
}

func (h *hidlInterface) Name() string {
	return h.ModuleBase.Name() + "_interface"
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
