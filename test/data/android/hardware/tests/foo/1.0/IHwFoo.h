#ifndef HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFoo_H_
#define HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFoo_H_

#include <android/hardware/tests/foo/1.0/IFoo.h>

#include <android/hardware/tests/foo/1.0/BnFooCallback.h>

#include <hidl/HidlSupport.h>
#include <hidl/Status.h>
#include <hwbinder/IBinder.h>
#include <hwbinder/IInterface.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

struct IHwFoo : public IFoo, public ::android::hardware::IInterface {
  DECLARE_HWBINDER_META_INTERFACE(Foo);

  enum Call {
    DOTHIS = ::android::hardware::IBinder::FIRST_CALL_TRANSACTION,
    DOTHATANDRETURNSOMETHING,
    DOQUITEABIT,
    DOSOMETHINGELSE,
    DOSTUFFANDRETURNASTRING,
    MAPTHISVECTOR,
    CALLME,
    USEANENUM,
    HAVEAGOOBERVEC,
    HAVEAGOOBER,
    HAVEAGOOBERARRAY,
    HAVEATYPEFROMANOTHERFILE,
    HAVESOMESTRINGS,
    HAVEASTRINGVEC,
    CallCount
  };

};

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android

#endif  // HIDL_GENERATED_android_hardware_tests_foo_V1_0_IHwFoo_H_
