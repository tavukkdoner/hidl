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

	"github.com/google/blueprint"
)

func init() {
	android.RegisterModuleType("hidl_interface", hidlInterfaceFactory)
	android.RegisterModuleType("hidl_package_root", packageRootFactory)
}

var (
	pctx = android.NewPackageContext("android/soong/hidl")

	packageRootRule = pctx.StaticRule("packageRootRule", blueprint.RuleParams{
		// Depfile: FIXME
		Command:     "cp current.txt ${Output}",
		Description: "Generates current.txt file for use by hidl generated libraries.",
	}, "Output")

	hidlGen = pctx.HostBinToolVariable("hidlGen", "hidl-gen")

	hidlGenRule = pctx.StaticRule("hidlGenRule", blueprint.RuleParams{
		// Depfile: FIXME
		Command:     "${hidlGen} -o ${genDir} -L ${language} ${packageRoots} ${name}",
		Description: "HIDL HAL generated library definitions.",
	}, "genDir", "language", "packageRoots")
)

