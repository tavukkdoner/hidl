#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpressionExt_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpressionExt_H_

#include <future>
#include <android/hardware/tests/expression/1.0/IExpressionExt.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct BsExpressionExt : IExpressionExt {
  explicit BsExpressionExt(const sp<IExpressionExt> impl);
  // Methods from IExpressionExt follow.
  ::android::hardware::Return<void> foo3(const int32_t* array /* int32_t[20] */)  {
    return mImpl->foo3(array);
  }
  ::android::hardware::Return<void> foo1(const int32_t* array /* int32_t[static_cast<int32_t>(IExpression::Constants::CONST_FOO)] */)  {
    return mImpl->foo1(array);
  }

private:
  const sp<IExpressionExt> mImpl;
};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_BsExpressionExt_H_
