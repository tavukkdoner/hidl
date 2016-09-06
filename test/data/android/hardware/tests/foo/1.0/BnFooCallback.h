#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_BnFooCallback_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_BnFooCallback_H_

#include <android/hardware/tests/foo/1.0/IHwFooCallback.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct BnFooCallback : public ::android::hardware::BnInterface<IFooCallback, IHwFooCallback> {
  explicit BnFooCallback(const ::android::sp<IFooCallback> &_hidl_impl);

  ::android::status_t onTransact(
      uint32_t _hidl_code,
      const ::android::hardware::Parcel &_hidl_data,
      ::android::hardware::Parcel *_hidl_reply,
      uint32_t _hidl_flags = 0,
      TransactCallback _hidl_cb = nullptr) override;

  // Methods from IFooCallback follow.
  inline ::android::hardware::Status heyItsYou(const ::android::sp<IFooCallback>& cb)  {
    return mImpl->heyItsYou(cb);
  };
  inline ::android::hardware::Return<bool> heyItsYouIsntIt(const ::android::sp<IFooCallback>& cb)  {
    return mImpl->heyItsYouIsntIt(cb);
  };
  inline ::android::hardware::Status heyItsTheMeaningOfLife(uint8_t tmol)  {
    return mImpl->heyItsTheMeaningOfLife(tmol);
  };
  inline ::android::hardware::Status reportResults(int64_t ns, reportResults_cb _hidl_cb)  {
    return mImpl->reportResults(ns, _hidl_cb);
  };
  inline ::android::hardware::Status youBlockedMeFor(const int64_t callerBlockedInfo[3])  {
    return mImpl->youBlockedMeFor(callerBlockedInfo);
  };

};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_BnFooCallback_H_
