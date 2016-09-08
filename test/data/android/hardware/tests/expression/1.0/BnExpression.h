#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpression_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpression_H_

#include <android/hardware/tests/expression/1.0/IHwExpression.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct BnExpression : public ::android::hardware::BnInterface<IExpression, IHwExpression> {
  explicit BnExpression(const ::android::sp<IExpression> &_hidl_impl);

  ::android::status_t onTransact(
      uint32_t _hidl_code,
      const ::android::hardware::Parcel &_hidl_data,
      ::android::hardware::Parcel *_hidl_reply,
      uint32_t _hidl_flags = 0,
      TransactCallback _hidl_cb = nullptr) override;

  enum class InstruPoint : uint8_t {
    entry = 0,
    exit = 1,
  };
  using instru_cb = std::function<void(
      const InstruPoint ins_point, 
      const char *package, 
      const char *interface, 
      const char* method, 
      std::vector<void *> args)>; 
  std::vector<instru_cb> instru_callbacks;

  // Methods from IExpression follow.

};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_BnExpression_H_
