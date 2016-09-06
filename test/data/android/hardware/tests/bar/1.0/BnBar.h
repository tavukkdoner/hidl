#ifndef HIDL_GENERATED_android_hardware_tests_bar_V1_0_BnBar_H_
#define HIDL_GENERATED_android_hardware_tests_bar_V1_0_BnBar_H_

#include <android/hardware/tests/bar/1.0/IHwBar.h>

namespace android {
namespace hardware {
namespace tests {
namespace bar {
namespace V1_0 {

struct BnBar : public ::android::hardware::BnInterface<IBar, IHwBar> {
  explicit BnBar(const ::android::sp<IBar> &_hidl_impl);

  ::android::status_t onTransact(
      uint32_t _hidl_code,
      const ::android::hardware::Parcel &_hidl_data,
      ::android::hardware::Parcel *_hidl_reply,
      uint32_t _hidl_flags = 0,
      TransactCallback _hidl_cb = nullptr) override;

  // Methods from ::android::hardware::tests::foo::V1_0::IFoo follow.
  inline ::android::hardware::Status doThis(float param)  {
    return mImpl->doThis(param);
  };
  inline ::android::hardware::Return<int32_t> doThatAndReturnSomething(int64_t param)  {
    return mImpl->doThatAndReturnSomething(param);
  };
  inline ::android::hardware::Return<double> doQuiteABit(int32_t a, int64_t b, float c, double d)  {
    return mImpl->doQuiteABit(a, b, c, d);
  };
  inline ::android::hardware::Status doSomethingElse(const int32_t param[15], doSomethingElse_cb _hidl_cb)  {
    return mImpl->doSomethingElse(param, _hidl_cb);
  };
  inline ::android::hardware::Status doStuffAndReturnAString(doStuffAndReturnAString_cb _hidl_cb)  {
    return mImpl->doStuffAndReturnAString(_hidl_cb);
  };
  inline ::android::hardware::Status mapThisVector(const ::android::hardware::hidl_vec<int32_t>& param, mapThisVector_cb _hidl_cb)  {
    return mImpl->mapThisVector(param, _hidl_cb);
  };
  inline ::android::hardware::Status callMe(const ::android::sp<::android::hardware::tests::foo::V1_0::IFooCallback>& cb)  {
    return mImpl->callMe(cb);
  };
  inline ::android::hardware::Return<::android::hardware::tests::foo::V1_0::IFoo::SomeEnum> useAnEnum(::android::hardware::tests::foo::V1_0::IFoo::SomeEnum zzz)  {
    return mImpl->useAnEnum(zzz);
  };
  inline ::android::hardware::Status haveAGooberVec(const ::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober>& param)  {
    return mImpl->haveAGooberVec(param);
  };
  inline ::android::hardware::Status haveAGoober(const ::android::hardware::tests::foo::V1_0::IFoo::Goober& g)  {
    return mImpl->haveAGoober(g);
  };
  inline ::android::hardware::Status haveAGooberArray(const ::android::hardware::tests::foo::V1_0::IFoo::Goober lots[20])  {
    return mImpl->haveAGooberArray(lots);
  };
  inline ::android::hardware::Status haveATypeFromAnotherFile(const ::android::hardware::tests::foo::V1_0::Abc& def)  {
    return mImpl->haveATypeFromAnotherFile(def);
  };
  inline ::android::hardware::Status haveSomeStrings(const ::android::hardware::hidl_string array[3], haveSomeStrings_cb _hidl_cb)  {
    return mImpl->haveSomeStrings(array, _hidl_cb);
  };
  inline ::android::hardware::Status haveAStringVec(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& vector, haveAStringVec_cb _hidl_cb)  {
    return mImpl->haveAStringVec(vector, _hidl_cb);
  };

  // Methods from IBar follow.
  inline ::android::hardware::Status thisIsNew()  {
    return mImpl->thisIsNew();
  };

};

}  // namespace V1_0
}  // namespace bar
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_bar_V1_0_BnBar_H_
