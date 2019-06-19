# Copyright (C) 2019 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

hidl-lint-zip-dir := $(call intermediates-dir-for,FAKE,all-hidl-lints)
hidl-lint-zip := $(hidl-lint-zip-dir)/hidl-lint.zip

$(hidl-lint-zip): $(ALL_HIDL_LINTS) $(SOONG_ZIP)
	mkdir -p $(hidl-lint-zip-dir) && \
	$(SOONG_ZIP) -o $(hidl-lint-zip) -C $(SOONG_OUT_DIR)/.intermediates $(addprefix -f , $(ALL_HIDL_LINTS))

.PHONY: dist_files
$(call dist-for-goals,dist_files,$(hidl-lint-zip))
