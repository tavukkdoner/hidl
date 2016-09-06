#include <android/hardware/tests/bar/1.0//BpBar.h>
#include <android/hardware/tests/bar/1.0//BnBar.h>
#ifdef ENABLE_VTS_TRACING
#include <test/vts/proto/ComponentSpecificationMessage.pb.h>
#include <VtsProfilingInterface.h>
#endif

namespace android {
namespace hardware {
namespace tests {
namespace bar {
namespace V1_0 {

BpBar::BpBar(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
    : BpInterface<IHwBar>(_hidl_impl) {
}

::android::hardware::Status BpBar::doThis(float param) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeFloat(param);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOTHIS, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Return<int32_t> BpBar::doThatAndReturnSomething(int64_t param) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  int32_t result;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeInt64(param);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOTHATANDRETURNSOMETHING, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_err = _hidl_reply.readInt32(&result);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<int32_t>(result);

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<int32_t>(_hidl_status);
}

::android::hardware::Return<double> BpBar::doQuiteABit(int32_t a, int64_t b, float c, double d) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  double something;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeInt32(a);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeInt64(b);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeFloat(c);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeDouble(d);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOQUITEABIT, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_err = _hidl_reply.readDouble(&something);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<double>(something);

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<double>(_hidl_status);
}

::android::hardware::Status BpBar::doSomethingElse(const int32_t param[15], doSomethingElse_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  const int32_t* something;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_param_parent;

  _hidl_err = _hidl_data.writeBuffer(param, 15 * sizeof(int32_t), &_hidl_param_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOSOMETHINGELSE, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  size_t _hidl_something_parent;

  something = (const int32_t *)_hidl_reply.readBuffer(&_hidl_something_parent);

  if (something == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  if (_hidl_cb != nullptr) {
    _hidl_cb(something);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::doStuffAndReturnAString(doStuffAndReturnAString_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  const ::android::hardware::hidl_string* something;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOSTUFFANDRETURNASTRING, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  size_t _hidl_something_parent;

  something = (const ::android::hardware::hidl_string *)_hidl_reply.readBuffer(&_hidl_something_parent);
  if (something == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  _hidl_err = const_cast<::android::hardware::hidl_string *>(something)->readEmbeddedFromParcel(
      _hidl_reply,
      _hidl_something_parent,
      0 /* parentOffset */);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (_hidl_cb != nullptr) {
    _hidl_cb(*something);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::mapThisVector(const ::android::hardware::hidl_vec<int32_t>& param, mapThisVector_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  const ::android::hardware::hidl_vec<int32_t>* something;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_param_parent;

  _hidl_err = _hidl_data.writeBuffer(&param, sizeof(param), &_hidl_param_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_param_child;

  _hidl_err = param.writeEmbeddedToParcel(
      &_hidl_data,
      _hidl_param_parent,
      0 /* parentOffset */, &_hidl_param_child);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::MAPTHISVECTOR, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  size_t _hidl_something_parent;

  something = (const ::android::hardware::hidl_vec<int32_t> *)_hidl_reply.readBuffer(&_hidl_something_parent);

  if (something == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  size_t _hidl_something_child;

  _hidl_err = const_cast<::android::hardware::hidl_vec<int32_t> *>(something)->readEmbeddedFromParcel(
      _hidl_reply,
      _hidl_something_parent,
      0 /* parentOffset */, &_hidl_something_child);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (_hidl_cb != nullptr) {
    _hidl_cb(*something);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::callMe(const ::android::sp<::android::hardware::tests::foo::V1_0::IFooCallback>& cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (cb->isRemote()) {
    _hidl_err = _hidl_data.writeStrongBinder(::android::hardware::tests::foo::V1_0::IHwFooCallback::asBinder(static_cast<::android::hardware::tests::foo::V1_0::IHwFooCallback*>(cb.get())));
  } else {
    _hidl_err = _hidl_data.writeStrongBinder(new ::android::hardware::tests::foo::V1_0::BnFooCallback (cb));
  }
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::CALLME, _hidl_data, &_hidl_reply, ::android::hardware::IBinder::FLAG_ONEWAY);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Return<::android::hardware::tests::foo::V1_0::IFoo::SomeEnum> BpBar::useAnEnum(::android::hardware::tests::foo::V1_0::IFoo::SomeEnum zzz) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  ::android::hardware::tests::foo::V1_0::IFoo::SomeEnum sleepy;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeUint8((uint8_t)zzz);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::USEANENUM, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_err = _hidl_reply.readUint8((uint8_t *)&sleepy);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<::android::hardware::tests::foo::V1_0::IFoo::SomeEnum>(sleepy);

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<::android::hardware::tests::foo::V1_0::IFoo::SomeEnum>(_hidl_status);
}

::android::hardware::Status BpBar::haveAGooberVec(const ::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober>& param) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_param_parent;

  _hidl_err = _hidl_data.writeBuffer(&param, sizeof(param), &_hidl_param_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_param_child;

  _hidl_err = param.writeEmbeddedToParcel(
      &_hidl_data,
      _hidl_param_parent,
      0 /* parentOffset */, &_hidl_param_child);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  for (size_t _hidl_index = 0; _hidl_index < param.size(); ++_hidl_index) {
    _hidl_err = param[_hidl_index].writeEmbeddedToParcel(
        &_hidl_data,
        _hidl_param_child,
        _hidl_index * sizeof(::android::hardware::tests::foo::V1_0::IFoo::Goober));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBERVEC, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::haveAGoober(const ::android::hardware::tests::foo::V1_0::IFoo::Goober& g) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_g_parent;

  _hidl_err = _hidl_data.writeBuffer(&g, sizeof(g), &_hidl_g_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = g.writeEmbeddedToParcel(
      &_hidl_data,
      _hidl_g_parent,
      0 /* parentOffset */);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBER, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::haveAGooberArray(const ::android::hardware::tests::foo::V1_0::IFoo::Goober lots[20]) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_lots_parent;

  _hidl_err = _hidl_data.writeBuffer(lots, 20 * sizeof(::android::hardware::tests::foo::V1_0::IFoo::Goober), &_hidl_lots_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  for (size_t _hidl_index = 0; _hidl_index < 20; ++_hidl_index) {
    _hidl_err = lots[_hidl_index].writeEmbeddedToParcel(
        &_hidl_data,
        _hidl_lots_parent,
        0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::tests::foo::V1_0::IFoo::Goober));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBERARRAY, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::haveATypeFromAnotherFile(const ::android::hardware::tests::foo::V1_0::Abc& def) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_def_parent;

  _hidl_err = _hidl_data.writeBuffer(&def, sizeof(def), &_hidl_def_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = def.writeEmbeddedToParcel(
      &_hidl_data,
      _hidl_def_parent,
      0 /* parentOffset */);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEATYPEFROMANOTHERFILE, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::haveSomeStrings(const ::android::hardware::hidl_string array[3], haveSomeStrings_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  const ::android::hardware::hidl_string* result;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_array_parent;

  _hidl_err = _hidl_data.writeBuffer(array, 3 * sizeof(::android::hardware::hidl_string), &_hidl_array_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  for (size_t _hidl_index = 0; _hidl_index < 3; ++_hidl_index) {
    _hidl_err = array[_hidl_index].writeEmbeddedToParcel(
        &_hidl_data,
        _hidl_array_parent,
        0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::hidl_string));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVESOMESTRINGS, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  size_t _hidl_result_parent;

  result = (const ::android::hardware::hidl_string *)_hidl_reply.readBuffer(&_hidl_result_parent);

  if (result == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  for (size_t _hidl_index = 0; _hidl_index < 2; ++_hidl_index) {
    _hidl_err = const_cast<::android::hardware::hidl_string *>(&result[_hidl_index])->readEmbeddedFromParcel(
        _hidl_reply,
        _hidl_result_parent,
        0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::hidl_string));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  if (_hidl_cb != nullptr) {
    _hidl_cb(result);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::haveAStringVec(const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& vector, haveAStringVec_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  const ::android::hardware::hidl_vec<::android::hardware::hidl_string>* result;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_vector_parent;

  _hidl_err = _hidl_data.writeBuffer(&vector, sizeof(vector), &_hidl_vector_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_vector_child;

  _hidl_err = vector.writeEmbeddedToParcel(
      &_hidl_data,
      _hidl_vector_parent,
      0 /* parentOffset */, &_hidl_vector_child);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  for (size_t _hidl_index = 0; _hidl_index < vector.size(); ++_hidl_index) {
    _hidl_err = vector[_hidl_index].writeEmbeddedToParcel(
        &_hidl_data,
        _hidl_vector_child,
        _hidl_index * sizeof(::android::hardware::hidl_string));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEASTRINGVEC, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  size_t _hidl_result_parent;

  result = (const ::android::hardware::hidl_vec<::android::hardware::hidl_string> *)_hidl_reply.readBuffer(&_hidl_result_parent);

  if (result == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  size_t _hidl_result_child;

  _hidl_err = const_cast<::android::hardware::hidl_vec<::android::hardware::hidl_string> *>(result)->readEmbeddedFromParcel(
      _hidl_reply,
      _hidl_result_parent,
      0 /* parentOffset */, &_hidl_result_child);

  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  for (size_t _hidl_index = 0; _hidl_index < result->size(); ++_hidl_index) {
    _hidl_err = const_cast<::android::hardware::hidl_string *>(&(*result)[_hidl_index])->readEmbeddedFromParcel(
        _hidl_reply,
        _hidl_result_child,
        _hidl_index * sizeof(::android::hardware::hidl_string));

    if (_hidl_err != ::android::OK) { goto _hidl_error; }

  }

  if (_hidl_cb != nullptr) {
    _hidl_cb(*result);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpBar::thisIsNew() {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::bar::V1_0::IHwBar::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::bar::V1_0::IHwBar::Call::THISISNEW, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

IMPLEMENT_HWBINDER_META_INTERFACE(Bar, "android.hardware.tests.bar@1.0::IBar");

BnBar::BnBar(const ::android::sp<IBar> &_hidl_impl)
    : BnInterface<IBar, IHwBar>(_hidl_impl) {
}

::android::status_t BnBar::onTransact(
    uint32_t _hidl_code,
    const ::android::hardware::Parcel &_hidl_data,
    ::android::hardware::Parcel *_hidl_reply,
    uint32_t _hidl_flags,
    TransactCallback _hidl_cb) {
  ::android::status_t _hidl_err = ::android::OK;

  switch (_hidl_code) {
    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOTHIS:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      float param;

      _hidl_err = _hidl_data.readFloat(&param);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_param = entry_msg.add_arg();
      arg_param->set_type(vts::TYPE_SCALAR);
      arg_param->mutable_scalar_value()->set_float_t(param);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          doThis(param));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOTHATANDRETURNSOMETHING:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      int64_t param;

      _hidl_err = _hidl_data.readInt64(&param);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_param = entry_msg.add_arg();
      arg_param->set_type(vts::TYPE_SCALAR);
      arg_param->mutable_scalar_value()->set_int64_t(param);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      int32_t result = doThatAndReturnSomething(param);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeInt32(result);
      /* _hidl_err ignored! */

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage exit_msg;

      auto* return_val = exit_msg.add_return_type_hidl();
      return_val->set_type(vts::TYPE_SCALAR);
      return_val->mutable_scalar_value()->set_int32_t(result);
      vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
      #endif

      _hidl_cb(*_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOQUITEABIT:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      int32_t a;
      int64_t b;
      float c;
      double d;

      _hidl_err = _hidl_data.readInt32(&a);
      if (_hidl_err != ::android::OK) { break; }

      _hidl_err = _hidl_data.readInt64(&b);
      if (_hidl_err != ::android::OK) { break; }

      _hidl_err = _hidl_data.readFloat(&c);
      if (_hidl_err != ::android::OK) { break; }

      _hidl_err = _hidl_data.readDouble(&d);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_a = entry_msg.add_arg();
      arg_a->set_type(vts::TYPE_SCALAR);
      arg_a->mutable_scalar_value()->set_int32_t(a);

      auto *arg_b = entry_msg.add_arg();
      arg_b->set_type(vts::TYPE_SCALAR);
      arg_b->mutable_scalar_value()->set_int64_t(b);

      auto *arg_c = entry_msg.add_arg();
      arg_c->set_type(vts::TYPE_SCALAR);
      arg_c->mutable_scalar_value()->set_float_t(c);

      auto *arg_d = entry_msg.add_arg();
      arg_d->set_type(vts::TYPE_SCALAR);
      arg_d->mutable_scalar_value()->set_double_t(d);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      double something = doQuiteABit(a, b, c, d);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeDouble(something);
      /* _hidl_err ignored! */

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage exit_msg;

      auto* return_val = exit_msg.add_return_type_hidl();
      return_val->set_type(vts::TYPE_SCALAR);
      return_val->mutable_scalar_value()->set_double_t(something);
      vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
      #endif

      _hidl_cb(*_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOSOMETHINGELSE:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const int32_t* param;

      size_t _hidl_param_parent;

      param = (const int32_t *)_hidl_data.readBuffer(&_hidl_param_parent);

      if (param == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_param = entry_msg.add_arg();
      arg_param->set_type(vts::TYPE_ARRAY);
      for (int i = 0; i < 15; i++) {
        auto *arg_param_i = arg_param->add_vector_value();
        arg_param_i->set_type(vts::TYPE_SCALAR);
        arg_param_i->mutable_scalar_value()->set_int32_t(param[i]);
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          doSomethingElse(param, [&](const auto &something) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_something_parent;

            _hidl_err = _hidl_reply->writeBuffer(something, 32 * sizeof(int32_t), &_hidl_something_parent);
            /* _hidl_err ignored! */

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_something = exit_msg.add_return_type_hidl();
            return_something->set_type(vts::TYPE_ARRAY);
            for (int i = 0; i < 32; i++) {
              auto *return_something_i = return_something->add_vector_value();
              return_something_i->set_type(vts::TYPE_SCALAR);
              return_something_i->mutable_scalar_value()->set_int32_t(something[i]);
            }

            vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
            #endif

            _hidl_cb(*_hidl_reply);
          }
      ));

      if (!_hidl_callbackCalled) {
        _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      }

      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::DOSTUFFANDRETURNASTRING:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          doStuffAndReturnAString([&](const auto &something) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_something_parent;

            _hidl_err = _hidl_reply->writeBuffer(&something, sizeof(something), &_hidl_something_parent);
            /* _hidl_err ignored! */

            _hidl_err = something.writeEmbeddedToParcel(
                _hidl_reply,
                _hidl_something_parent,
                0 /* parentOffset */);

            /* _hidl_err ignored! */

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_something = exit_msg.add_return_type_hidl();
            return_something->set_type(vts::TYPE_STRING);
            return_something->mutable_string_value()->set_message(something.c_str());
            return_something->mutable_string_value()->set_length(something.size());

            vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
            #endif

            _hidl_cb(*_hidl_reply);
          }
      ));

      if (!_hidl_callbackCalled) {
        _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      }

      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::MAPTHISVECTOR:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::hidl_vec<int32_t>* param;

      size_t _hidl_param_parent;

      param = (const ::android::hardware::hidl_vec<int32_t> *)_hidl_data.readBuffer(&_hidl_param_parent);

      if (param == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      size_t _hidl_param_child;

      _hidl_err = const_cast<::android::hardware::hidl_vec<int32_t> *>(param)->readEmbeddedFromParcel(
          _hidl_data,
          _hidl_param_parent,
          0 /* parentOffset */, &_hidl_param_child);

      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_param = entry_msg.add_arg();
      arg_param->set_type(vts::TYPE_VECTOR);
      for (int i = 0; i < (int)(*param).size(); i++) {
        auto *arg_param_i = arg_param->add_vector_value();
        arg_param_i->set_type(vts::TYPE_SCALAR);
        arg_param_i->mutable_scalar_value()->set_int32_t((*param)[i]);
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          mapThisVector(*param, [&](const auto &something) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_something_parent;

            _hidl_err = _hidl_reply->writeBuffer(&something, sizeof(something), &_hidl_something_parent);
            /* _hidl_err ignored! */

            size_t _hidl_something_child;

            _hidl_err = something.writeEmbeddedToParcel(
                _hidl_reply,
                _hidl_something_parent,
                0 /* parentOffset */, &_hidl_something_child);

            /* _hidl_err ignored! */

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_something = exit_msg.add_return_type_hidl();
            return_something->set_type(vts::TYPE_VECTOR);
            for (int i = 0; i < (int)something.size(); i++) {
              auto *return_something_i = return_something->add_vector_value();
              return_something_i->set_type(vts::TYPE_SCALAR);
              return_something_i->mutable_scalar_value()->set_int32_t(something[i]);
            }

            vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
            #endif

            _hidl_cb(*_hidl_reply);
          }
      ));

      if (!_hidl_callbackCalled) {
        _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      }

      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::CALLME:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      ::android::sp<::android::hardware::tests::foo::V1_0::IFooCallback> cb;

      {
        ::android::sp<::android::hardware::IBinder> _hidl_cb_binder;
        _hidl_err = _hidl_data.readNullableStrongBinder(&_hidl_cb_binder);
        if (_hidl_err != ::android::OK) { break; }

        cb = ::android::hardware::tests::foo::V1_0::IHwFooCallback::asInterface(_hidl_cb_binder);
      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_cb = entry_msg.add_arg();
      arg_cb->set_type(vts::TYPE_HIDL_CALLBACK);
      arg_cb->set_hidl_callback_type("IFooCallback");

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          callMe(cb));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::USEANENUM:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      ::android::hardware::tests::foo::V1_0::IFoo::SomeEnum zzz;

      _hidl_err = _hidl_data.readUint8((uint8_t *)&zzz);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_zzz = entry_msg.add_arg();
      arg_zzz->set_type(vts::TYPE_ENUM);
      arg_zzz->mutable_enum_value()->add_value(static_cast<uint8_t>(zzz));

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::tests::foo::V1_0::IFoo::SomeEnum sleepy = useAnEnum(zzz);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeUint8((uint8_t)sleepy);
      /* _hidl_err ignored! */

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage exit_msg;

      auto* return_val = exit_msg.add_return_type_hidl();
      return_val->set_type(vts::TYPE_ENUM);
      return_val->mutable_enum_value()->add_value(static_cast<uint8_t>(sleepy));
      vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
      #endif

      _hidl_cb(*_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBERVEC:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober>* param;

      size_t _hidl_param_parent;

      param = (const ::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober> *)_hidl_data.readBuffer(&_hidl_param_parent);

      if (param == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      size_t _hidl_param_child;

      _hidl_err = const_cast<::android::hardware::hidl_vec<::android::hardware::tests::foo::V1_0::IFoo::Goober> *>(param)->readEmbeddedFromParcel(
          _hidl_data,
          _hidl_param_parent,
          0 /* parentOffset */, &_hidl_param_child);

      if (_hidl_err != ::android::OK) { break; }

      for (size_t _hidl_index = 0; _hidl_index < param->size(); ++_hidl_index) {
        _hidl_err = const_cast<::android::hardware::tests::foo::V1_0::IFoo::Goober *>(&(*param)[_hidl_index])->readEmbeddedFromParcel(
            _hidl_data,
            _hidl_param_child,
            _hidl_index * sizeof(::android::hardware::tests::foo::V1_0::IFoo::Goober));

        if (_hidl_err != ::android::OK) { break; }

      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_param = entry_msg.add_arg();
      arg_param->set_type(vts::TYPE_VECTOR);
      for (int i = 0; i < (int)(*param).size(); i++) {
        auto *arg_param_i = arg_param->add_vector_value();
        arg_param_i->set_type(vts::TYPE_STRUCT);
        auto *arg_param_i_q = arg_param_i->add_struct_value();
        arg_param_i_q->set_type(vts::TYPE_SCALAR);
        arg_param_i_q->mutable_scalar_value()->set_int32_t((*param)[i].q);
        auto *arg_param_i_name = arg_param_i->add_struct_value();
        arg_param_i_name->set_type(vts::TYPE_STRING);
        arg_param_i_name->mutable_string_value()->set_message((*param)[i].name.c_str());
        arg_param_i_name->mutable_string_value()->set_length((*param)[i].name.size());
        auto *arg_param_i_address = arg_param_i->add_struct_value();
        arg_param_i_address->set_type(vts::TYPE_STRING);
        arg_param_i_address->mutable_string_value()->set_message((*param)[i].address.c_str());
        arg_param_i_address->mutable_string_value()->set_length((*param)[i].address.size());
        auto *arg_param_i_numbers = arg_param_i->add_struct_value();
        arg_param_i_numbers->set_type(vts::TYPE_ARRAY);
        for (int i = 0; i < 10; i++) {
          auto *arg_param_i_numbers_i = arg_param_i_numbers->add_vector_value();
          arg_param_i_numbers_i->set_type(vts::TYPE_SCALAR);
          arg_param_i_numbers_i->mutable_scalar_value()->set_double_t((*param)[i].numbers[i]);
        }
        auto *arg_param_i_fumble = arg_param_i->add_struct_value();
        arg_param_i_fumble->set_type(vts::TYPE_STRUCT);
        auto *arg_param_i_fumble_x = arg_param_i_fumble->add_struct_value();
        arg_param_i_fumble_x->set_type(vts::TYPE_SCALAR);
        arg_param_i_fumble_x->mutable_scalar_value()->set_float_t((*param)[i].fumble.x);
        auto *arg_param_i_gumble = arg_param_i->add_struct_value();
        arg_param_i_gumble->set_type(vts::TYPE_STRUCT);
        auto *arg_param_i_gumble_x = arg_param_i_gumble->add_struct_value();
        arg_param_i_gumble_x->set_type(vts::TYPE_SCALAR);
        arg_param_i_gumble_x->mutable_scalar_value()->set_float_t((*param)[i].gumble.x);
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          haveAGooberVec(*param));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBER:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::tests::foo::V1_0::IFoo::Goober* g;

      size_t _hidl_g_parent;

      g = (const ::android::hardware::tests::foo::V1_0::IFoo::Goober *)_hidl_data.readBuffer(&_hidl_g_parent);
      if (g == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      _hidl_err = const_cast<::android::hardware::tests::foo::V1_0::IFoo::Goober *>(g)->readEmbeddedFromParcel(
          _hidl_data,
          _hidl_g_parent,
          0 /* parentOffset */);

      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_g = entry_msg.add_arg();
      arg_g->set_type(vts::TYPE_STRUCT);
      auto *arg_g_q = arg_g->add_struct_value();
      arg_g_q->set_type(vts::TYPE_SCALAR);
      arg_g_q->mutable_scalar_value()->set_int32_t((*g).q);
      auto *arg_g_name = arg_g->add_struct_value();
      arg_g_name->set_type(vts::TYPE_STRING);
      arg_g_name->mutable_string_value()->set_message((*g).name.c_str());
      arg_g_name->mutable_string_value()->set_length((*g).name.size());
      auto *arg_g_address = arg_g->add_struct_value();
      arg_g_address->set_type(vts::TYPE_STRING);
      arg_g_address->mutable_string_value()->set_message((*g).address.c_str());
      arg_g_address->mutable_string_value()->set_length((*g).address.size());
      auto *arg_g_numbers = arg_g->add_struct_value();
      arg_g_numbers->set_type(vts::TYPE_ARRAY);
      for (int i = 0; i < 10; i++) {
        auto *arg_g_numbers_i = arg_g_numbers->add_vector_value();
        arg_g_numbers_i->set_type(vts::TYPE_SCALAR);
        arg_g_numbers_i->mutable_scalar_value()->set_double_t((*g).numbers[i]);
      }
      auto *arg_g_fumble = arg_g->add_struct_value();
      arg_g_fumble->set_type(vts::TYPE_STRUCT);
      auto *arg_g_fumble_x = arg_g_fumble->add_struct_value();
      arg_g_fumble_x->set_type(vts::TYPE_SCALAR);
      arg_g_fumble_x->mutable_scalar_value()->set_float_t((*g).fumble.x);
      auto *arg_g_gumble = arg_g->add_struct_value();
      arg_g_gumble->set_type(vts::TYPE_STRUCT);
      auto *arg_g_gumble_x = arg_g_gumble->add_struct_value();
      arg_g_gumble_x->set_type(vts::TYPE_SCALAR);
      arg_g_gumble_x->mutable_scalar_value()->set_float_t((*g).gumble.x);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          haveAGoober(*g));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEAGOOBERARRAY:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::tests::foo::V1_0::IFoo::Goober* lots;

      size_t _hidl_lots_parent;

      lots = (const ::android::hardware::tests::foo::V1_0::IFoo::Goober *)_hidl_data.readBuffer(&_hidl_lots_parent);

      if (lots == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      for (size_t _hidl_index = 0; _hidl_index < 20; ++_hidl_index) {
        _hidl_err = const_cast<::android::hardware::tests::foo::V1_0::IFoo::Goober *>(&lots[_hidl_index])->readEmbeddedFromParcel(
            _hidl_data,
            _hidl_lots_parent,
            0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::tests::foo::V1_0::IFoo::Goober));

        if (_hidl_err != ::android::OK) { break; }

      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_lots = entry_msg.add_arg();
      arg_lots->set_type(vts::TYPE_ARRAY);
      for (int i = 0; i < 20; i++) {
        auto *arg_lots_i = arg_lots->add_vector_value();
        arg_lots_i->set_type(vts::TYPE_STRUCT);
        auto *arg_lots_i_q = arg_lots_i->add_struct_value();
        arg_lots_i_q->set_type(vts::TYPE_SCALAR);
        arg_lots_i_q->mutable_scalar_value()->set_int32_t(lots[i].q);
        auto *arg_lots_i_name = arg_lots_i->add_struct_value();
        arg_lots_i_name->set_type(vts::TYPE_STRING);
        arg_lots_i_name->mutable_string_value()->set_message(lots[i].name.c_str());
        arg_lots_i_name->mutable_string_value()->set_length(lots[i].name.size());
        auto *arg_lots_i_address = arg_lots_i->add_struct_value();
        arg_lots_i_address->set_type(vts::TYPE_STRING);
        arg_lots_i_address->mutable_string_value()->set_message(lots[i].address.c_str());
        arg_lots_i_address->mutable_string_value()->set_length(lots[i].address.size());
        auto *arg_lots_i_numbers = arg_lots_i->add_struct_value();
        arg_lots_i_numbers->set_type(vts::TYPE_ARRAY);
        for (int i = 0; i < 10; i++) {
          auto *arg_lots_i_numbers_i = arg_lots_i_numbers->add_vector_value();
          arg_lots_i_numbers_i->set_type(vts::TYPE_SCALAR);
          arg_lots_i_numbers_i->mutable_scalar_value()->set_double_t(lots[i].numbers[i]);
        }
        auto *arg_lots_i_fumble = arg_lots_i->add_struct_value();
        arg_lots_i_fumble->set_type(vts::TYPE_STRUCT);
        auto *arg_lots_i_fumble_x = arg_lots_i_fumble->add_struct_value();
        arg_lots_i_fumble_x->set_type(vts::TYPE_SCALAR);
        arg_lots_i_fumble_x->mutable_scalar_value()->set_float_t(lots[i].fumble.x);
        auto *arg_lots_i_gumble = arg_lots_i->add_struct_value();
        arg_lots_i_gumble->set_type(vts::TYPE_STRUCT);
        auto *arg_lots_i_gumble_x = arg_lots_i_gumble->add_struct_value();
        arg_lots_i_gumble_x->set_type(vts::TYPE_SCALAR);
        arg_lots_i_gumble_x->mutable_scalar_value()->set_float_t(lots[i].gumble.x);
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          haveAGooberArray(lots));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEATYPEFROMANOTHERFILE:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::tests::foo::V1_0::Abc* def;

      size_t _hidl_def_parent;

      def = (const ::android::hardware::tests::foo::V1_0::Abc *)_hidl_data.readBuffer(&_hidl_def_parent);
      if (def == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      _hidl_err = const_cast<::android::hardware::tests::foo::V1_0::Abc *>(def)->readEmbeddedFromParcel(
          _hidl_data,
          _hidl_def_parent,
          0 /* parentOffset */);

      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_def = entry_msg.add_arg();
      arg_def->set_type(vts::TYPE_STRUCT);
      auto *arg_def_x = arg_def->add_struct_value();
      arg_def_x->set_type(vts::TYPE_STRING);
      arg_def_x->mutable_string_value()->set_message((*def).x.c_str());
      arg_def_x->mutable_string_value()->set_length((*def).x.size());
      auto *arg_def_y = arg_def->add_struct_value();
      arg_def_y->set_type(vts::TYPE_SCALAR);
      arg_def_y->mutable_scalar_value()->set_float_t((*def).y);
      auto *arg_def_z = arg_def->add_struct_value();

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          haveATypeFromAnotherFile(*def));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVESOMESTRINGS:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::hidl_string* array;

      size_t _hidl_array_parent;

      array = (const ::android::hardware::hidl_string *)_hidl_data.readBuffer(&_hidl_array_parent);

      if (array == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      for (size_t _hidl_index = 0; _hidl_index < 3; ++_hidl_index) {
        _hidl_err = const_cast<::android::hardware::hidl_string *>(&array[_hidl_index])->readEmbeddedFromParcel(
            _hidl_data,
            _hidl_array_parent,
            0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::hidl_string));

        if (_hidl_err != ::android::OK) { break; }

      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_array = entry_msg.add_arg();
      arg_array->set_type(vts::TYPE_ARRAY);
      for (int i = 0; i < 3; i++) {
        auto *arg_array_i = arg_array->add_vector_value();
        arg_array_i->set_type(vts::TYPE_STRING);
        arg_array_i->mutable_string_value()->set_message(array[i].c_str());
        arg_array_i->mutable_string_value()->set_length(array[i].size());
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          haveSomeStrings(array, [&](const auto &result) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_result_parent;

            _hidl_err = _hidl_reply->writeBuffer(result, 2 * sizeof(::android::hardware::hidl_string), &_hidl_result_parent);
            /* _hidl_err ignored! */

            for (size_t _hidl_index = 0; _hidl_index < 2; ++_hidl_index) {
              _hidl_err = result[_hidl_index].writeEmbeddedToParcel(
                  _hidl_reply,
                  _hidl_result_parent,
                  0 /* parentOffset */ + _hidl_index * sizeof(::android::hardware::hidl_string));

              /* _hidl_err ignored! */

            }

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_result = exit_msg.add_return_type_hidl();
            return_result->set_type(vts::TYPE_ARRAY);
            for (int i = 0; i < 2; i++) {
              auto *return_result_i = return_result->add_vector_value();
              return_result_i->set_type(vts::TYPE_STRING);
              return_result_i->mutable_string_value()->set_message(result[i].c_str());
              return_result_i->mutable_string_value()->set_length(result[i].size());
            }

            vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
            #endif

            _hidl_cb(*_hidl_reply);
          }
      ));

      if (!_hidl_callbackCalled) {
        _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      }

      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFoo::Call::HAVEASTRINGVEC:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFoo::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const ::android::hardware::hidl_vec<::android::hardware::hidl_string>* vector;

      size_t _hidl_vector_parent;

      vector = (const ::android::hardware::hidl_vec<::android::hardware::hidl_string> *)_hidl_data.readBuffer(&_hidl_vector_parent);

      if (vector == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      size_t _hidl_vector_child;

      _hidl_err = const_cast<::android::hardware::hidl_vec<::android::hardware::hidl_string> *>(vector)->readEmbeddedFromParcel(
          _hidl_data,
          _hidl_vector_parent,
          0 /* parentOffset */, &_hidl_vector_child);

      if (_hidl_err != ::android::OK) { break; }

      for (size_t _hidl_index = 0; _hidl_index < vector->size(); ++_hidl_index) {
        _hidl_err = const_cast<::android::hardware::hidl_string *>(&(*vector)[_hidl_index])->readEmbeddedFromParcel(
            _hidl_data,
            _hidl_vector_child,
            _hidl_index * sizeof(::android::hardware::hidl_string));

        if (_hidl_err != ::android::OK) { break; }

      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_vector = entry_msg.add_arg();
      arg_vector->set_type(vts::TYPE_VECTOR);
      for (int i = 0; i < (int)(*vector).size(); i++) {
        auto *arg_vector_i = arg_vector->add_vector_value();
        arg_vector_i->set_type(vts::TYPE_STRING);
        arg_vector_i->mutable_string_value()->set_message((*vector)[i].c_str());
        arg_vector_i->mutable_string_value()->set_length((*vector)[i].size());
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          haveAStringVec(*vector, [&](const auto &result) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_result_parent;

            _hidl_err = _hidl_reply->writeBuffer(&result, sizeof(result), &_hidl_result_parent);
            /* _hidl_err ignored! */

            size_t _hidl_result_child;

            _hidl_err = result.writeEmbeddedToParcel(
                _hidl_reply,
                _hidl_result_parent,
                0 /* parentOffset */, &_hidl_result_child);

            /* _hidl_err ignored! */

            for (size_t _hidl_index = 0; _hidl_index < result.size(); ++_hidl_index) {
              _hidl_err = result[_hidl_index].writeEmbeddedToParcel(
                  _hidl_reply,
                  _hidl_result_child,
                  _hidl_index * sizeof(::android::hardware::hidl_string));

              /* _hidl_err ignored! */

            }

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_result = exit_msg.add_return_type_hidl();
            return_result->set_type(vts::TYPE_VECTOR);
            for (int i = 0; i < (int)result.size(); i++) {
              auto *return_result_i = return_result->add_vector_value();
              return_result_i->set_type(vts::TYPE_STRING);
              return_result_i->mutable_string_value()->set_message(result[i].c_str());
              return_result_i->mutable_string_value()->set_length(result[i].size());
            }

            vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
            #endif

            _hidl_cb(*_hidl_reply);
          }
      ));

      if (!_hidl_callbackCalled) {
        _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      }

      break;
    }

    case ::android::hardware::tests::bar::V1_0::IHwBar::Call::THISISNEW:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::bar::V1_0::IHwBar::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      ::android::hardware::Status _hidl_status(
          thisIsNew());

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    default:
    {
      return ::android::hardware::BnInterface<IBar, IHwBar>::onTransact(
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

IMPLEMENT_REGISTER_AND_GET_SERVICE(Bar)
}  // namespace V1_0
}  // namespace bar
}  // namespace tests
}  // namespace hardware
}  // namespace android
