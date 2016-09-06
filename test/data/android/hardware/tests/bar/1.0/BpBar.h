#ifndef HIDL_GENERATED_android_hardware_tests_bar_V1_0_BpBar_H_
#define HIDL_GENERATED_android_hardware_tests_bar_V1_0_BpBar_H_

#include <android/hardware/tests/bar/1.0/IHwBar.h>

namespace android {
namespace hardware {
namespace tests {
namespace bar {
namespace V1_0 {

struct BpBar : public ::android::hardware::BpInterface<IHwBar> {
  explicit BpBar(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

  virtual bool isRemote() const { return true; } 

  // Methods from ::android::hardware::tests::foo::V1_0::IFoo follow.
  ::android::hardware::Status doThis(float param) override;
  ::android::hardware::Return<int32_t> doThatAndReturnSomething(int64_t param) override;
  ::android::hardware::Return<double> doQuiteABit(int32_t a, int64_t b, float c, double d) override;
  ::android::hardware::Status doSomethingElse(const int32_t param[15], doSomethingElse_cb _hidl_cb) override;
  ::android::hardware::Status doStuffAndReturnAString(doStuffAndReturnAString_cb _hidl_cb) override;
  ::android::hardware::Status mapThisVector(const ::android::hardware::hidl_vec<int32_t>& param, mapThisVector_cb _hidl_cb) override;
  ::android::hardware::Status callMe(const ::android::sp<::android::hardware::tests::foo::V1_0::IFooCallback>& cb) override;
  ::android::hardware::Return<::android::hardware::tests::foo::V1_0::IFoo::SomeEnum> useAnEnum(::android::hardware::tests::foo::V1_0::IFoo::SomeEnum zzz) override;
  ::android::hardware::Status haveAGooberVec(const ::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober>& param) override;
  ::android::hardware::Status haveAGoober(const ::android::hardware::tests::foo::V1_0::IFoo::Goober& g) override;
  ::android::hardware::Status haveAGooberArray(const ::android::hardware::tests::foo::V1_0::IFoo::Goober lots[20]) override;
  ::android::hardware::Status haveATypeFromAnotherFile(const ::android::hardware::tests::foo::V1_0::Abc& def) override;
  ::android::hardware::Status haveSomeStrings(const ::android::hardware::hidl_string array[3], haveSomeStrings_cb _hidl_cb) override;
  ::android::hardware::Status haveAStringVec(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& vector, haveAStringVec_cb _hidl_cb) override;

  // Methods from IBar follow.
  ::android::hardware::Status thisIsNew() override;

};

}  // namespace V1_0
}  // namespace bar
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_bar_V1_0_BpBar_H_
