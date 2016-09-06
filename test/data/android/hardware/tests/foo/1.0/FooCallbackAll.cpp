#include <android/hardware/tests/foo/1.0//BpFooCallback.h>
#include <android/hardware/tests/foo/1.0//BnFooCallback.h>
#ifdef ENABLE_VTS_TRACING
#include <test/vts/proto/ComponentSpecificationMessage.pb.h>
#include <VtsProfilingInterface.h>
#endif

namespace android {
namespace hardware {
namespace tests {
namespace foo {
namespace V1_0 {

BpFooCallback::BpFooCallback(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
    : BpInterface<IHwFooCallback>(_hidl_impl) {
}

::android::hardware::Status BpFooCallback::heyItsYou(const ::android::sp<IFooCallback>& cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (cb->isRemote()) {
    _hidl_err = _hidl_data.writeStrongBinder(::android::hardware::tests::foo::V1_0::IHwFooCallback::asBinder(static_cast<::android::hardware::tests::foo::V1_0::IHwFooCallback*>(cb.get())));
  } else {
    _hidl_err = _hidl_data.writeStrongBinder(new ::android::hardware::tests::foo::V1_0::BnFooCallback (cb));
  }
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSYOU, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Return<bool> BpFooCallback::heyItsYouIsntIt(const ::android::sp<IFooCallback>& cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  bool yesOrNo;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (cb->isRemote()) {
    _hidl_err = _hidl_data.writeStrongBinder(::android::hardware::tests::foo::V1_0::IHwFooCallback::asBinder(static_cast<::android::hardware::tests::foo::V1_0::IHwFooCallback*>(cb.get())));
  } else {
    _hidl_err = _hidl_data.writeStrongBinder(new ::android::hardware::tests::foo::V1_0::BnFooCallback (cb));
  }
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSYOUISNTIT, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_err = _hidl_reply.readBool(&yesOrNo);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<bool>(yesOrNo);

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return ::android::hardware::Return<bool>(_hidl_status);
}

::android::hardware::Status BpFooCallback::heyItsTheMeaningOfLife(uint8_t tmol) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeUint8(tmol);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSTHEMEANINGOFLIFE, _hidl_data, &_hidl_reply, ::android::hardware::IBinder::FLAG_ONEWAY);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpFooCallback::reportResults(int64_t ns, reportResults_cb _hidl_cb) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  int64_t leftNs;
  const IFooCallback::InvokeInfo* invokeInfo;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_data.writeInt64(ns);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::REPORTRESULTS, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

  _hidl_err = _hidl_reply.readInt64(&leftNs);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_invokeInfo_parent;

  invokeInfo = (const IFooCallback::InvokeInfo *)_hidl_reply.readBuffer(&_hidl_invokeInfo_parent);

  if (invokeInfo == nullptr) {
    _hidl_err = ::android::UNKNOWN_ERROR;
    goto _hidl_error;
  }

  if (_hidl_cb != nullptr) {
    _hidl_cb(leftNs, invokeInfo);
  }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

::android::hardware::Status BpFooCallback::youBlockedMeFor(const int64_t callerBlockedInfo[3]) {
  ::android::hardware::Parcel _hidl_data;
  ::android::hardware::Parcel _hidl_reply;
  ::android::status_t _hidl_err;
  ::android::hardware::Status _hidl_status;

  _hidl_err = _hidl_data.writeInterfaceToken(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  size_t _hidl_callerBlockedInfo_parent;

  _hidl_err = _hidl_data.writeBuffer(callerBlockedInfo, 3 * sizeof(int64_t), &_hidl_callerBlockedInfo_parent);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = remote()->transact(::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::YOUBLOCKEDMEFOR, _hidl_data, &_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  _hidl_err = _hidl_status.readFromParcel(_hidl_reply);
  if (_hidl_err != ::android::OK) { goto _hidl_error; }

  if (!_hidl_status.isOk()) { return _hidl_status; }

_hidl_error:
  _hidl_status.setFromStatusT(_hidl_err);
  return _hidl_status;
}

IMPLEMENT_HWBINDER_META_INTERFACE(FooCallback, "android.hardware.tests.foo@1.0::IFooCallback");

BnFooCallback::BnFooCallback(const ::android::sp<IFooCallback> &_hidl_impl)
    : BnInterface<IFooCallback, IHwFooCallback>(_hidl_impl) {
}

::android::status_t BnFooCallback::onTransact(
    uint32_t _hidl_code,
    const ::android::hardware::Parcel &_hidl_data,
    ::android::hardware::Parcel *_hidl_reply,
    uint32_t _hidl_flags,
    TransactCallback _hidl_cb) {
  ::android::status_t _hidl_err = ::android::OK;

  switch (_hidl_code) {
    case ::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSYOU:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      ::android::sp<IFooCallback> cb;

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
          heyItsYou(cb));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSYOUISNTIT:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      ::android::sp<IFooCallback> cb;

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

      bool yesOrNo = heyItsYouIsntIt(cb);

      ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

      _hidl_err = _hidl_reply->writeBool(yesOrNo);
      /* _hidl_err ignored! */

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage exit_msg;

      auto* return_val = exit_msg.add_return_type_hidl();
      return_val->set_type(vts::TYPE_SCALAR);
      return_val->mutable_scalar_value()->set_bool_t(yesOrNo);
      vts::VtsProfilingInterface::getInstance().AddTraceEvent(exit_msg);
      #endif

      _hidl_cb(*_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::HEYITSTHEMEANINGOFLIFE:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      uint8_t tmol;

      _hidl_err = _hidl_data.readUint8(&tmol);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_tmol = entry_msg.add_arg();
      arg_tmol->set_type(vts::TYPE_SCALAR);
      arg_tmol->mutable_scalar_value()->set_uint8_t(tmol);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          heyItsTheMeaningOfLife(tmol));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    case ::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::REPORTRESULTS:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      int64_t ns;

      _hidl_err = _hidl_data.readInt64(&ns);
      if (_hidl_err != ::android::OK) { break; }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_ns = entry_msg.add_arg();
      arg_ns->set_type(vts::TYPE_SCALAR);
      arg_ns->mutable_scalar_value()->set_int64_t(ns);

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      bool _hidl_callbackCalled = false;

      ::android::hardware::Status _hidl_status(
          reportResults(ns, [&](const auto &leftNs, const auto &invokeInfo) {
            _hidl_callbackCalled = true;

            ::android::hardware::Status::ok().writeToParcel(_hidl_reply);

            _hidl_err = _hidl_reply->writeInt64(leftNs);
            /* _hidl_err ignored! */

            size_t _hidl_invokeInfo_parent;

            _hidl_err = _hidl_reply->writeBuffer(invokeInfo, 3 * sizeof(IFooCallback::InvokeInfo), &_hidl_invokeInfo_parent);
            /* _hidl_err ignored! */

            #ifdef ENABLE_VTS_TRACING
            vts::FunctionSpecificationMessage exit_msg;

            auto *return_leftNs = exit_msg.add_return_type_hidl();
            return_leftNs->set_type(vts::TYPE_SCALAR);
            return_leftNs->mutable_scalar_value()->set_int64_t(leftNs);

            auto *return_invokeInfo = exit_msg.add_return_type_hidl();
            return_invokeInfo->set_type(vts::TYPE_ARRAY);
            for (int i = 0; i < 3; i++) {
              auto *return_invokeInfo_i = return_invokeInfo->add_vector_value();
              return_invokeInfo_i->set_type(vts::TYPE_STRUCT);
              auto *return_invokeInfo_i_invoked = return_invokeInfo_i->add_struct_value();
              return_invokeInfo_i_invoked->set_type(vts::TYPE_SCALAR);
              return_invokeInfo_i_invoked->mutable_scalar_value()->set_bool_t(invokeInfo[i].invoked);
              auto *return_invokeInfo_i_callerBlockedNs = return_invokeInfo_i->add_struct_value();
              return_invokeInfo_i_callerBlockedNs->set_type(vts::TYPE_SCALAR);
              return_invokeInfo_i_callerBlockedNs->mutable_scalar_value()->set_int64_t(invokeInfo[i].callerBlockedNs);
              auto *return_invokeInfo_i_timeNs = return_invokeInfo_i->add_struct_value();
              return_invokeInfo_i_timeNs->set_type(vts::TYPE_SCALAR);
              return_invokeInfo_i_timeNs->mutable_scalar_value()->set_int64_t(invokeInfo[i].timeNs);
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

    case ::android::hardware::tests::foo::V1_0::IHwFooCallback::Call::YOUBLOCKEDMEFOR:
    {
      if (!_hidl_data.enforceInterface(::android::hardware::tests::foo::V1_0::IHwFooCallback::descriptor)) {
        _hidl_err = ::android::BAD_TYPE;
        break;
      }

      const int64_t* callerBlockedInfo;

      size_t _hidl_callerBlockedInfo_parent;

      callerBlockedInfo = (const int64_t *)_hidl_data.readBuffer(&_hidl_callerBlockedInfo_parent);

      if (callerBlockedInfo == nullptr) {
        _hidl_err = ::android::UNKNOWN_ERROR;
        break;
      }

      #ifdef ENABLE_VTS_TRACING
      vts::FunctionSpecificationMessage entry_msg;

      auto *arg_callerBlockedInfo = entry_msg.add_arg();
      arg_callerBlockedInfo->set_type(vts::TYPE_ARRAY);
      for (int i = 0; i < 3; i++) {
        auto *arg_callerBlockedInfo_i = arg_callerBlockedInfo->add_vector_value();
        arg_callerBlockedInfo_i->set_type(vts::TYPE_SCALAR);
        arg_callerBlockedInfo_i->mutable_scalar_value()->set_int64_t(callerBlockedInfo[i]);
      }

      vts::VtsProfilingInterface::getInstance().AddTraceEvent(entry_msg);
      #endif

      ::android::hardware::Status _hidl_status(
          youBlockedMeFor(callerBlockedInfo));

      _hidl_err = _hidl_status.writeToParcel(_hidl_reply);
      break;
    }

    default:
    {
      return ::android::hardware::BnInterface<IFooCallback, IHwFooCallback>::onTransact(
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

IMPLEMENT_REGISTER_AND_GET_SERVICE(FooCallback)
}  // namespace V1_0
}  // namespace foo
}  // namespace tests
}  // namespace hardware
}  // namespace android
