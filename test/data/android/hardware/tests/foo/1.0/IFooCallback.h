#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFooCallback_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFooCallback_H_

#include <hidl/HidlSupport.h>
#include <hidl/IServiceManager.h>
#include <hidl/Status.h>
#include <utils/NativeHandle.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct IFooCallback : virtual public RefBase {
  struct InvokeInfo {
    bool invoked;
    int64_t callerBlockedNs;
    int64_t timeNs;
  };

  virtual bool isRemote() const { return false; } 

  using reportResults_cb = std::function<void(int64_t leftNs, const IFooCallback::InvokeInfo invokeInfo[3])>;

  virtual ::android::hardware::Status heyItsYou(const ::android::sp<IFooCallback>& cb) = 0;
  virtual ::android::hardware::Return<bool> heyItsYouIsntIt(const ::android::sp<IFooCallback>& cb) = 0;
  virtual ::android::hardware::Status heyItsTheMeaningOfLife(uint8_t tmol) = 0;
  virtual ::android::hardware::Status reportResults(int64_t ns, reportResults_cb _hidl_cb = nullptr) = 0;
  virtual ::android::hardware::Status youBlockedMeFor(const int64_t callerBlockedInfo[3]) = 0;
  DECLARE_REGISTER_AND_GET_SERVICE(FooCallback)
};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFooCallback_H_
