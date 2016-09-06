#ifndef HIDL_GENERATED_android_hardware_tests_bar_V1_0_IBar_H_
#define HIDL_GENERATED_android_hardware_tests_bar_V1_0_IBar_H_

#include <android/hardware/tests/foo/1.0/IFoo.h>

#include <hidl/HidlSupport.h>
#include <hidl/IServiceManager.h>
#include <hidl/Status.h>
#include <utils/NativeHandle.h>

namespace android {
namespace hardware {
namespace tests {
namespace bar {
namespace V1_0 {

struct IBar : public ::android::hardware::tests::foo::V1_0::IFoo {
  virtual bool isRemote() const { return false; } 

  virtual ::android::hardware::Status thisIsNew() = 0;
  DECLARE_REGISTER_AND_GET_SERVICE(Bar)
};

}  // namespace V1_0
}  // namespace bar
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_bar_V1_0_IBar_H_
