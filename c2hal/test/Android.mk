LOCAL_PATH:= $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := c2hal_test_deps
LOCAL_MODULE_CLASS := FAKE

include $(BUILD_SYSTEM)/base_rules.mk

# Workaround for multiple tool dependency
# of c2hal_test
c2hal_test: $(SOONG_HOST_OUT_EXECUTABLES)/c2hal $(SOONG_HOST_OUT_EXECUTABLES)/hidl-gen


$(LOCAL_BUILT_MODULE): c2hal_test
	$(hide) touch $@
