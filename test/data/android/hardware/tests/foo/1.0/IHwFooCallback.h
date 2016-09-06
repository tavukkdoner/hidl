#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFooCallback_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFooCallback_H_

#include <android/hardware/tests/foo/1.0/IFooCallback.h>


#include <hidl/HidlSupport.h>
#include <hidl/Status.h>
#include <hwbinder/IBinder.h>
#include <hwbinder/IInterface.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct IHwFooCallback : public IFooCallback, public ::android::hardware::IInterface {
  DECLARE_HWBINDER_META_INTERFACE(FooCallback);

  enum Call {
    HEYITSYOU = ::android::hardware::IBinder::FIRST_CALL_TRANSACTION,
    HEYITSYOUISNTIT,
    HEYITSTHEMEANINGOFLIFE,
    REPORTRESULTS,
    YOUBLOCKEDMEFOR,
    CallCount
  };

};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFooCallback_H_
