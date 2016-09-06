#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_types_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_types_H_

#include <hidl/HidlSupport.h>
#include <hidl/IServiceManager.h>
#include <utils/NativeHandle.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct Abc {
  ::android::hardware::hidl_string x;
  float y;
  const ::native_handle_t* z;

  ::android::status_t readEmbeddedFromParcel(
      const ::android::hardware::Parcel &parcel,
      size_t parentHandle,
      size_t parentOffset);

  ::android::status_t writeEmbeddedToParcel(
      ::android::hardware::Parcel *parcel,
      size_t parentHandle,
      size_t parentOffset) const;
};


}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_types_H_
