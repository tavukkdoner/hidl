#ifndef HIDL_GENERATED_android_hardware_tests_bar_V1_0_IHwBar_H_
#define HIDL_GENERATED_android_hardware_tests_bar_V1_0_IHwBar_H_

#include <android/hardware/tests/bar/1.0/IBar.h>

#include <android/hardware/tests/foo/1.0/BnFoo.h>

#include <hidl/HidlSupport.h>
#include <hidl/Status.h>
#include <hwbinder/IBinder.h>
#include <hwbinder/IInterface.h>

namespace android {
namespace hardware {
namespace tests {
namespace bar {
namespace V1_0 {

struct IHwBar : public IBar, public ::android::hardware::IInterface {
  DECLARE_HWBINDER_META_INTERFACE(Bar);

  enum Call {
    THISISNEW = ::android::hardware::tests::foo::V1_0::IHwFoo::Call::CallCount,
    CallCount
  };

};

}  // namespace V1_0
}  // namespace bar
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_bar_V1_0_IHwBar_H_
