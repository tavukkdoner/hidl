#ifndef HIDL_GENERATED_android_hardware_tests_expression_V1_0_IHwExpressionExt_H_
#define HIDL_GENERATED_android_hardware_tests_expression_V1_0_IHwExpressionExt_H_

#include <android/hardware/tests/expression/1.0/IExpressionExt.h>

#include <android/hardware/tests/expression/1.0/BnExpression.h>

#include <hidl/HidlSupport.h>
#include <hidl/Status.h>
#include <hwbinder/IBinder.h>
#include <hwbinder/IInterface.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

struct IHwExpressionExt : public IExpressionExt, public ::android::hardware::IInterface {
  DECLARE_HWBINDER_META_INTERFACE(ExpressionExt);

  enum Call {
    FOO3 = ::android::hardware::IBinder::FIRST_CALL_TRANSACTION,
    FOO1,
    CallCount
  };

};

}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_expression_V1_0_IHwExpressionExt_H_
