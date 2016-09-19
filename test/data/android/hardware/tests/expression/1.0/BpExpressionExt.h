#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_BpExpressionExt_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_BpExpressionExt_H_

#include <android/hardware/tests/expression/1.0/IHwExpressionExt.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct BpExpressionExt : public ::android::hardware::BpInterface<IHwExpressionExt> {
  explicit BpExpressionExt(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

  virtual bool isRemote() const { return true; }

  // Methods from IExpressionExt follow.
  ::android::hardware::Return<void> foo3(const int32_t* array /* int32_t[20] */)  override;
  ::android::hardware::Return<void> foo1(const int32_t* array /* int32_t[static_cast<int32_t>(IExpression::Constants::CONST_FOO)] */)  override;

};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_BpExpressionExt_H_
