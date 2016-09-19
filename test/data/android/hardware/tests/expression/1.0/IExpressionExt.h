#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_IExpressionExt_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_IExpressionExt_H_

#include <android/hardware/tests/expression/1.0/IExpression.h>

#include <hidl/HidlSupport.h>
#include <hidl/IServiceManager.h>
#include <hidl/MQDescriptor.h>
#include <hidl/Status.h>
#include <utils/NativeHandle.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct IExpressionExt : virtual public RefBase {
  constexpr static hidl_version version = {1,0};
  virtual const hidl_version& getInterfaceVersion() const {
    return version;
  }

  virtual bool isRemote() const { return false; }

  virtual ::android::hardware::Return<void> foo3(const int32_t* array /* int32_t[20] */) = 0;
  virtual ::android::hardware::Return<void> foo1(const int32_t* array /* int32_t[static_cast<int32_t>(IExpression::Constants::CONST_FOO)] */) = 0;
  DECLARE_REGISTER_AND_GET_SERVICE(ExpressionExt)
};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_IExpressionExt_H_
