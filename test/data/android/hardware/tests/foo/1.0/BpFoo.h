#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFoo_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFoo_H_

#include <android/hardware/tests/foo/1.0/IHwFoo.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct BpFoo : public ::android::hardware::BpInterface<IHwFoo> {
  explicit BpFoo(const ::android::sp<::android::hardware::IBinder> &_hidl_impl);

  virtual bool isRemote() const { return true; } 

  // Methods from IFoo follow.
  ::android::hardware::Status doThis(float param) override;
  ::android::hardware::Return<int32_t> doThatAndReturnSomething(int64_t param) override;
  ::android::hardware::Return<double> doQuiteABit(int32_t a, int64_t b, float c, double d) override;
  ::android::hardware::Status doSomethingElse(const int32_t param[15], doSomethingElse_cb _hidl_cb) override;
  ::android::hardware::Status doStuffAndReturnAString(doStuffAndReturnAString_cb _hidl_cb) override;
  ::android::hardware::Status mapThisVector(const ::android::hardware::hidl_vec<int32_t>& param, mapThisVector_cb _hidl_cb) override;
  ::android::hardware::Status callMe(const ::android::sp<IFooCallback>& cb) override;
  ::android::hardware::Return<IFoo::SomeEnum> useAnEnum(IFoo::SomeEnum zzz) override;
  ::android::hardware::Status haveAGooberVec(const ::android::hardware::hidl_vec<IFoo::Goober>& param) override;
  ::android::hardware::Status haveAGoober(const IFoo::Goober& g) override;
  ::android::hardware::Status haveAGooberArray(const IFoo::Goober lots[20]) override;
  ::android::hardware::Status haveATypeFromAnotherFile(const Abc& def) override;
  ::android::hardware::Status haveSomeStrings(const ::android::hardware::hidl_string array[3], haveSomeStrings_cb _hidl_cb) override;
  ::android::hardware::Status haveAStringVec(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& vector, haveAStringVec_cb _hidl_cb) override;

};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_BpFoo_H_
