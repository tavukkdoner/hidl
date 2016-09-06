#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFooCallback_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFooCallback_H_

#include <android/hardware/tests/foo/1.0/IHwFooCallback.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct BpFooCallback : public ::android::hardware::BpInterface<IHwFooCallback> {
  explicit BpFooCallback(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

  virtual bool isRemote() const { return true; } 

  // Methods from IFooCallback follow.
  ::android::hardware::Status heyItsYou(const ::android::sp<IFooCallback>& cb) override;
  ::android::hardware::Return<bool> heyItsYouIsntIt(const ::android::sp<IFooCallback>& cb) override;
  ::android::hardware::Status heyItsTheMeaningOfLife(uint8_t tmol) override;
  ::android::hardware::Status reportResults(int64_t ns, reportResults_cb _hidl_cb) override;
  ::android::hardware::Status youBlockedMeFor(const int64_t callerBlockedInfo[3]) override;

};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFooCallback_H_
