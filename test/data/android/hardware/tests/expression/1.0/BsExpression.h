#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpression_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpression_H_

#include <future>
#include <android/hardware/tests/expression/1.0/IExpression.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct BsExpression : IExpression {
  explicit BsExpression(const sp<IExpression> impl);
  // Methods from IExpression follow.
  ::android::hardware::Return<void> foo1(const int32_t* array /* int32_t[(static_cast<int32_t>(Constants::CONST_FOO) + 1)] */)  {
    return mImpl->foo1(array);
  }
  ::android::hardware::Return<void> foo2(const int32_t* array /* int32_t[13] */)  {
    return mImpl->foo2(array);
  }
  ::android::hardware::Return<void> foo3(const int32_t* array /* int32_t[20] */)  {
    return mImpl->foo3(array);
  }

private:
  const sp<IExpression> mImpl;
};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpression_H_
