LOCAL_PATH:= $(call my-dir)

include $(CLEAR_VARS)
LOCAL_SRC_FILES := $(call all-subdir-java-files)
LOCAL_MODULE := bug36140237_java_lib
LOCAL_MODULE_STEM := bug36140237
LOCAL_MODULE_CLASS := JAVA_LIBRARIES
LOCAL_JAVA_LIBRARIES :=                         \
    android.hidl.base@1.0-java                  \
    android.hardware.bug36140237@1.0-java       \

include $(BUILD_JAVA_LIBRARY)

################################################################################

include $(CLEAR_VARS)
LOCAL_MODULE := bug36140237
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_SRC_FILES := bug36140237

LOCAL_ADDITIONAL_DEPENDENCIES :=                \
    bug36140237_java_lib                        \
    bug36140237_native                          \

LOCAL_REQUIRED_MODULES :=                       \
    bug36140237_java_lib                        \
    android.hidl.base@1.0-java                  \
    android.hardware.bug36140237@1.0-java

include $(BUILD_PREBUILT)
