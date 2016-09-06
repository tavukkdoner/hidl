#include <android/hardware/tests/foo/1.0/types.h>

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

::android::status_t Abc::readEmbeddedFromParcel(
    const ::android::hardware::Parcel &parcel,
    size_t parentHandle,
    size_t parentOffset) {
  ::android::status_t _hidl_err = ::android::OK;

  _hidl_err = const_cast<::android::hardware::hidl_string *>(&x)->readEmbeddedFromParcel(
      parcel,
      parentHandle,
      parentOffset + offsetof(Abc, x));

  if (_hidl_err != ::android::OK) { return _hidl_err; }

  const native_handle_t *_hidl_z_ptr = parcel.readEmbeddedNativeHandle(
      parentHandle,
      parentOffset + offsetof(Abc, z));

  if (_hidl_z_ptr == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    return _hidl_err;
  }

_hidl_error:
  return _hidl_err;
}

::android::status_t Abc::writeEmbeddedToParcel(
    ::android::hardware::Parcel *parcel,
    size_t parentHandle,
    size_t parentOffset) const {
  ::android::status_t _hidl_err = ::android::OK;

  _hidl_err = x.writeEmbeddedToParcel(
      parcel,
      parentHandle,
      parentOffset + offsetof(Abc, x));

  if (_hidl_err != ::android::OK) { return _hidl_err; }

  _hidl_err = parcel->writeEmbeddedNativeHandle(
      z,
      parentHandle,
      parentOffset + offsetof(Abc, z));

  if (_hidl_err != ::android::OK) { return _hidl_err; }

_hidl_error:
  return _hidl_err;
}

}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android
