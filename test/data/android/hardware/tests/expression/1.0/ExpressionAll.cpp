#include <android/hardware/tests/expression/1.0//BpExpression.h>
#include <android/hardware/tests/expression/1.0//BnExpression.h>
#include <android/hardware/tests/expression/1.0//BsExpression.h>
#include <cutils/properties.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

constexpr hidl_version IExpression::version;

BpExpression::BpExpression(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
    : BpInterface<IHwExpression>(_hidl_impl) {
}

::android::hardware::Return<void> BpExpression::foo1(const int32_t* array /* int32_t[(static_cast<int32_t>(Constants::CONST_FOO) + 1)] */) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_array_parent;

  _hidl_err = _hidl_data.writeBuffer(array, (static_cast<int32_t>(Constants::CONST_FOO) + 1) * sizeof(int32_t), &_hidl_array_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO1, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>();

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>(_hidl_status);
}

::android::hardware::Return<void> BpExpression::foo2(const int32_t* array /* int32_t[13] */) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_array_parent;

  _hidl_err = _hidl_data.writeBuffer(array, 13 * sizeof(int32_t), &_hidl_array_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO2, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>();

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>(_hidl_status);
}

::android::hardware::Return<void> BpExpression::foo3(const int32_t* array /* int32_t[20] */) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_array_parent;

  _hidl_err = _hidl_data.writeBuffer(array, 20 * sizeof(int32_t), &_hidl_array_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO3, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>();

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<void>(_hidl_status);
}

IMPLEMENT_HWBINDER_META_INTERFACE(Expression, "android.hardware.tests.expression@1.0::IExpression");

BnExpression::BnExpression(const ::android::sp<IExpression> &_hidl_impl)
    : BnInterface<IExpression, IHwExpression>(_hidl_impl) {
    enableInstrumentation = property_get_bool("hal.instrumentation.enable", false);
    registerInstrumentationCallbacks("android.hardware.tests.expression@1.0::IExpression", &instrumentationCallbacks);
}

::android::status_t BnExpression::onTransact(
    uint32_t _hidl_code,
    const ::android::hardware::Parcel &_hidl_data,
    ::android::hardware::Parcel *_hidl_reply,
    uint32_t _hidl_flags,
    TransactCallback _hidl_cb) {
  ::android::status_t _hidl_err = ::android::OK;

  switch (_hidl_code) {
    case ::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO1:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const int32_t* array /* int32_t[(static_cast<int32_t>(Constants::CONST_FOO) + 1)] */;

      size_t _hidl_array_parent;

      array = (const int32_t *)_hidl_data.readBuffer(&_hidl_array_parent);

      if (array == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      if (UNLIKELY(enableInstrumentation)) {
        std::vector<void *> args;
        args.push_back((void *)&array);
        for (auto callback: instrumentationCallbacks) {
          callback(InstrumentationEvent::SERVER_API_ENTRY, "android.hardware.tests.expression", "1.0", "IExpression", "foo1", &args);
        }
      }

      foo1(array);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO2:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const int32_t* array /* int32_t[13] */;

      size_t _hidl_array_parent;

      array = (const int32_t *)_hidl_data.readBuffer(&_hidl_array_parent);

      if (array == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      if (UNLIKELY(enableInstrumentation)) {
        std::vector<void *> args;
        args.push_back((void *)&array);
        for (auto callback: instrumentationCallbacks) {
          callback(InstrumentationEvent::SERVER_API_ENTRY, "android.hardware.tests.expression", "1.0", "IExpression", "foo2", &args);
        }
      }

      foo2(array);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::expression::V1_0::IHwExpression::Call::FOO3:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::expression::V1_0::IHwExpression::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const int32_t* array /* int32_t[20] */;

      size_t _hidl_array_parent;

      array = (const int32_t *)_hidl_data.readBuffer(&_hidl_array_parent);

      if (array == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      if (UNLIKELY(enableInstrumentation)) {
        std::vector<void *> args;
        args.push_back((void *)&array);
        for (auto callback: instrumentationCallbacks) {
          callback(InstrumentationEvent::SERVER_API_ENTRY, "android.hardware.tests.expression", "1.0", "IExpression", "foo3", &args);
        }
      }

      foo3(array);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);
      break;
    }

    default:
    {
      return ::android::hardware::BnInterface<IExpression, IHwExpression>::onTransact(
          _hidl_code, _hidl_data, _hidl_reply, _hidl_flags, _hidl_cb);
    }
  }

  if (_hidl_err == ::android::UNEXPECTED_NULL) {
    _hidl_err = ::android::hardware::Status::fromExceptionCode(
        ::android::hardware::Status::EX_NULL_POINTER)
            .writeToParcel(_hidl_reply);
  }

  return _hidl_err;
}

BsExpression::BsExpression(const sp<IExpression> impl) : mImpl(impl) {}

IMPLEMENT_REGISTER_AND_GET_SERVICE(Expression, "android.hardware.tests.expression@1.0-impl.so")
}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android
