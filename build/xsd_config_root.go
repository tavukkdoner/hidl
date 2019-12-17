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
	"github.com/google/blueprint"

	"android/soong/android"
)

var (
	xsdConfigRule = pctx.StaticRule("xsd_config_root", blueprint.RuleParams{
		Command:     "cp -f ${in} ${output}",
		Description: "copy audio_effects_conf.xsd: ${in} => ${output}",
	}, "output")
)

func init() {
	android.RegisterModuleType("xsd_config_root", xsdConfigRootFactory)
}

type xsdConfigRoot struct {
	android.ModuleBase

	currentPath android.OptionalPath
	genOutputs  android.Paths
}

var _ android.SourceFileProducer = (*xsdConfigRoot)(nil)

func (r *xsdConfigRoot) getCurrentPath() android.OptionalPath {
	return r.currentPath
}

func (r *xsdConfigRoot) generateCurrentFile(ctx android.ModuleContext) {
	if !r.currentPath.Valid() {
		return
	}

	output := android.PathForModuleGen(ctx, r.Name()+".xsd")
	r.genOutputs = append(r.genOutputs, output)

	ctx.ModuleBuild(pctx, android.ModuleBuildParams{
		Rule:   xsdConfigRule,
		Input:  r.currentPath.Path(),
		Output: output,
		Args: map[string]string{
			"output": output.String(),
		},
	})
}

func (r *xsdConfigRoot) Srcs() android.Paths {
	return r.genOutputs
}

func (r *xsdConfigRoot) GenerateAndroidBuildActions(ctx android.ModuleContext) {
	r.currentPath = android.ExistentPathForSource(ctx, ctx.ModuleDir(), "audio_effects_conf.xsd")
	r.generateCurrentFile(ctx)
}

func xsdConfigRootFactory() android.Module {
	r := &xsdConfigRoot{}
	android.InitAndroidModule(r)

	return r
}
