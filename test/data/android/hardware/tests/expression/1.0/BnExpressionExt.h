#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpressionExt_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpressionExt_H_

#include <android/hardware/tests/expression/1.0/IHwExpressionExt.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct BnExpressionExt : public ::android::hardware::BnInterface<IExpressionExt, IHwExpressionExt> {
  explicit BnExpressionExt(const ::android::sp<IExpressionExt> &_hidl_impl);

  ::android::status_t onTransact(
      uint32_t _hidl_code,
      const ::android::hardware::Parcel &_hidl_data,
      ::android::hardware::Parcel *_hidl_reply,
      uint32_t _hidl_flags = 0,
      TransactCallback _hidl_cb = nullptr) override;

  // Methods from IExpressionExt follow.
  inline ::android::hardware::Return<void> foo3(const int32_t* array /* int32_t[20] */)  {
    return mImpl->foo3(array);
  };
  inline ::android::hardware::Return<void> foo1(const int32_t* array /* int32_t[static_cast<int32_t>(IExpression::Constants::CONST_FOO)] */)  {
    return mImpl->foo1(array);
  };

  // for hidl instrumentation.
  std::vector<InstrumentationCallback> instrumentationCallbacks;

  bool enableInstrumentation = false;
};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpressionExt_H_
