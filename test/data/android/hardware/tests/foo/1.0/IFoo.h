#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFoo_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFoo_H_

#include <android/hardware/tests/foo/1.0/IFooCallback.h>
#include <android/hardware/tests/foo/1.0/types.h>

#include <hidl/HidlSupport.h>
#include <hidl/IServiceManager.h>
#include <hidl/Status.h>
#include <utils/NativeHandle.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct IFoo : virtual public RefBase {
  enum class SomeBaseEnum : uint8_t {
    bar = 66, // (int32_t)66
  };

  enum class SomeEnum : uint8_t {
    bar = 66, // (int32_t)66
    quux = 33, // (int32_t)33
    goober = 192, // (int32_t)192
    blah = goober,
  };

  struct Fumble {
    float x;
  };

  struct Goober {
    int32_t q;
    ::android::hardware::hidl_string name;
    ::android::hardware::hidl_string address;
    double numbers[10];
    IFoo::Fumble fumble;
    IFoo::Fumble gumble;

    ::android::status_t readEmbeddedFromParcel(
        const ::android::hardware::Parcel &parcel,
        size_t parentHandle,
        size_t parentOffset);

    ::android::status_t writeEmbeddedToParcel(
        ::android::hardware::Parcel *parcel,
        size_t parentHandle,
        size_t parentOffset) const;
  };

  virtual bool isRemote() const { return false; } 

  using doSomethingElse_cb = std::function<void(const int32_t something[32])>;
  using doStuffAndReturnAString_cb = std::function<void(const ::android::hardware::hidl_string& something)>;
  using mapThisVector_cb = std::function<void(const ::android::hardware::hidl_vec<int32_t>& something)>;
  using haveSomeStrings_cb = std::function<void(const ::android::hardware::hidl_string result[2])>;
  using haveAStringVec_cb = std::function<void(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& result)>;

  virtual ::android::hardware::Status doThis(float param) = 0;
  virtual ::android::hardware::Return<int32_t> doThatAndReturnSomething(int64_t param) = 0;
  virtual ::android::hardware::Return<double> doQuiteABit(int32_t a, int64_t b, float c, double d) = 0;
  virtual ::android::hardware::Status doSomethingElse(const int32_t param[15], doSomethingElse_cb _hidl_cb = nullptr) = 0;
  virtual ::android::hardware::Status doStuffAndReturnAString(doStuffAndReturnAString_cb _hidl_cb = nullptr) = 0;
  virtual ::android::hardware::Status mapThisVector(const ::android::hardware::hidl_vec<int32_t>& param, mapThisVector_cb _hidl_cb = nullptr) = 0;
  virtual ::android::hardware::Status callMe(const ::android::sp<IFooCallback>& cb) = 0;
  virtual ::android::hardware::Return<IFoo::SomeEnum> useAnEnum(IFoo::SomeEnum zzz) = 0;
  virtual ::android::hardware::Status haveAGooberVec(const ::android::hardware::hidl_vec<IFoo::Goober>& param) = 0;
  virtual ::android::hardware::Status haveAGoober(const IFoo::Goober& g) = 0;
  virtual ::android::hardware::Status haveAGooberArray(const IFoo::Goober lots[20]) = 0;
  virtual ::android::hardware::Status haveATypeFromAnotherFile(const Abc& def) = 0;
  virtual ::android::hardware::Status haveSomeStrings(const ::android::hardware::hidl_string array[3], haveSomeStrings_cb _hidl_cb = nullptr) = 0;
  virtual ::android::hardware::Status haveAStringVec(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& vector, haveAStringVec_cb _hidl_cb = nullptr) = 0;
  DECLARE_REGISTER_AND_GET_SERVICE(Foo)
};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_IFoo_H_
