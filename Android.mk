LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_MODULE := hidl-gen
LOCAL_MODULE_CLASS := EXECUTABLES
LOCAL_IS_HOST_MODULE := true

LOCAL_SRC_FILES :=              \
    Annotation.cpp              \
    ArrayType.cpp               \
    CompoundType.cpp            \
    ConstantExpression.cpp      \
    Coordinator.cpp             \
    EnumType.cpp                \
    FQName.cpp                  \
    generateCpp.cpp             \
    generateCppImpl.cpp         \
    generateJava.cpp            \
    generateVts.cpp             \
    GenericBinder.cpp           \
    HandleType.cpp              \
    hidl-gen_y.yy               \
    hidl-gen_l.ll               \
    Interface.cpp               \
    Method.cpp                  \
    NamedType.cpp               \
    PredefinedType.cpp          \
    ScalarType.cpp              \
    Scope.cpp                   \
    StringHelper.cpp            \
    StringType.cpp              \
    Type.cpp                    \
    TypeDef.cpp                 \
    VectorType.cpp              \
    AST.cpp                     \
    main.cpp                    \

LOCAL_SHARED_LIBRARIES :=       \
    libbase                     \
    liblog                      \

LOCAL_STATIC_LIBRARIES :=       \
    libutils                    \
    libhidl-gen-formatter-host  \

LOCAL_CFLAGS := -O0 -g -Wno-deprecated-register

include $(BUILD_HOST_EXECUTABLE)

include $(CLEAR_VARS)

LOCAL_MODULE := libhidl-gen-formatter-host
LOCAL_MODULE_CLASS := STATIC_LIBRARIES
LOCAL_IS_HOST_MODULE := true

LOCAL_SRC_FILES :=              \
    Formatter.cpp               \

LOCAL_STATIC_LIBRARIES :=       \
    libbase                     \
    libutils                    \

LOCAL_CFLAGS := -O0 -g

include $(BUILD_HOST_STATIC_LIBRARY)

include $(CLEAR_VARS)

LOCAL_MODULE := libhidl-gen-formatter
LOCAL_MODULE_CLASS := STATIC_LIBRARIES

LOCAL_SRC_FILES :=              \
    Formatter.cpp               \

LOCAL_STATIC_LIBRARIES :=       \
    libbase                     \
    libutils                    \

LOCAL_CFLAGS := -O0 -g

include $(BUILD_STATIC_LIBRARY)

include $(call all-makefiles-under,$(LOCAL_PATH))
