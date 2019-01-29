# Copyright 2019 Google Inc. All rights reserved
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

# -----------------------------------------------------------------
# sysconfig files for legacy hidl app lists

# (1): list of package names
# (2): file
define build-hidl-legacy-app-sysconfig
echo "<?xml version=\"1.0\" encoding=\"utf-8\"?>" > $2
echo "<config>" >> $2
$(foreach app_name,$(1),\
  echo "    <legacy-hidl-api-app package=\"$1\" />" >> $2)
echo "</config>" >> $2
endef

include $(CLEAR_VARS)
LOCAL_MODULE := product_legacy_hidl_apps_config.xml
LOCAL_MODULE_STEM := legacy_hidl_apps_config.xml
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_PATH := $(TARGET_OUT_PRODUCT)/etc/sysconfig
GEN := $(local-generated-sources-dir)/$(LOCAL_MODULE_STEM)
$(GEN): PRIVATE_APPS := $(PRODUCT_PRODUCT_LEGACY_HIDL_APPS)
$(GEN):
	$(call build-hidl-legacy-app-sysconfig,$(PRIVATE_APPS),$@)
LOCAL_PREBUILT_MODULE_FILE := $(GEN)
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE := system_legacy_hidl_apps_config.xml
LOCAL_MODULE_STEM := legacy_hidl_apps_config.xml
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_PATH := $(TARGET_OUT)/etc/sysconfig
GEN := $(local-generated-sources-dir)/$(LOCAL_MODULE_STEM)
$(GEN): PRIVATE_APPS := $(PRODUCT_SYSTEM_LEGACY_HIDL_APPS)
$(GEN):
	$(call build-hidl-legacy-app-sysconfig,$(PRIVATE_APPS),$@)
LOCAL_PREBUILT_MODULE_FILE := $(GEN)
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE := vendor_legacy_hidl_apps_config.xml
LOCAL_MODULE_STEM := legacy_hidl_apps_config.xml
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_PATH := $(TARGET_OUT_VENDOR)/etc/sysconfig
GEN := $(local-generated-sources-dir)/$(LOCAL_MODULE_STEM)
$(GEN): PRIVATE_APPS := $(PRODUCT_VENDOR_LEGACY_HIDL_APPS)
$(GEN):
	$(call build-hidl-legacy-app-sysconfig,$(PRIVATE_APPS),$@)
LOCAL_PREBUILT_MODULE_FILE := $(GEN)
include $(BUILD_PREBUILT)

include $(CLEAR_VARS)
LOCAL_MODULE := odm_legacy_hidl_apps_config.xml
LOCAL_MODULE_STEM := legacy_hidl_apps_config.xml
LOCAL_MODULE_CLASS := ETC
LOCAL_MODULE_PATH := $(TARGET_OUT_ODM)/etc/sysconfig
GEN := $(local-generated-sources-dir)/$(LOCAL_MODULE_STEM)
$(GEN): PRIVATE_APPS := $(PRODUCT_ODM_LEGACY_HIDL_APPS)
$(GEN):
	$(call build-hidl-legacy-app-sysconfig,$(PRIVATE_APPS),$@)
LOCAL_PREBUILT_MODULE_FILE := $(GEN)
include $(BUILD_PREBUILT)
