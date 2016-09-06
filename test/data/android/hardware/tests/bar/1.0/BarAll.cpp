#include <android/hardware/tests/bar/1.0//BpBar.h>
#include <android/hardware/tests/bar/1.0//BnBar.h>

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

      int32_t result = doThatAndReturnSomething(param);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeInt32(result);
      /* _hidl_err ignored! */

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

      double something = doQuiteABit(a, b, c, d);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeDouble(something);
      /* _hidl_err ignored! */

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

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          doSomethingElse(param, [&](const auto &something) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            size_t _hidl_something_parent;

            _hidl_err = _hidl_reply->writeBuffer(something, 32 * sizeof(int32_t), &_hidl_something_parent);
            /* _hidl_err ignored! */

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

      ::android::hardware::tests::foo::V1_0::IFoo::SomeEnum sleepy = useAnEnum(zzz);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeUint8((uint8_t)sleepy);
      /* _hidl_err ignored! */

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
