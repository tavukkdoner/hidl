#include <android/hardware/tests/expression/1.0//BpExpression.h>
#include <android/hardware/tests/expression/1.0//BnExpression.h>
#include <android-base/logging.h>
#include <dirent.h>
#include <dlfcn.h>
#include <string.h>

namespace android {
namespace hardware {
namespace tests {
namespace expression {
namespace V1_0 {

BpExpression::BpExpression(const ::android::sp<::android::hardware::IBinder> &_hidl_impl)
    : BpInterface<IHwExpression>(_hidl_impl) {
}

IMPLEMENT_HWBINDER_META_INTERFACE(Expression, "android.hardware.tests.expression@1.0::IExpression");

BnExpression::BnExpression(const ::android::sp<IExpression> &_hidl_impl)
    : BnInterface<IExpression, IHwExpression>(_hidl_impl) {
    initInstrumentation(); 
}

void BnExpression::initInstrumentation() {
  const std::string path = "/system/lib64/instrumentation";
  DIR* dir = opendir(path.c_str());
  if(dir == 0) {
    LOG(WARNING) << path << " does not exit. ";
    return;
  }

  struct dirent* file;
  while ((file = readdir(dir)) != NULL) {
    if (file->d_type != DT_REG) continue;
    LOG(INFO) << "found file: " << file->d_name;
    size_t name_len = strlen(file->d_name);
    if (name_len > 3 && !strcmp(&file->d_name[name_len-3],".so")) {
      LOG(INFO) << "found so file: " << file->d_name;
      void *handle = dlopen((path + "/" + file->d_name).c_str(), RTLD_NOW);
      if (handle == NULL) {
        char const *err_str = dlerror();
        LOG(WARNING) << "couldn't load file: " << file->d_name << "error: " << err_str;
        continue;
      }
      auto cb = (void (*)(const bool, const char*, const char*, const char*, std::vector<void *>))dlsym(handle, "Profile");
      if (cb == NULL) {
        LOG(WARNING) << "couldn't find symbol: Profile, error: " << dlerror();
        continue;
      }
      instruCallbacks.push_back(cb);
    }
  }
  closedir(dir);
}

::android::status_t BnExpression::onTransact(
    uint32_t _hidl_code,
    const ::android::hardware::Parcel &_hidl_data,
    ::android::hardware::Parcel *_hidl_reply,
    uint32_t _hidl_flags,
    TransactCallback _hidl_cb) {
  ::android::status_t _hidl_err = ::android::OK;

  switch (_hidl_code) {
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

IMPLEMENT_REGISTER_AND_GET_SERVICE(Expression)
}  // namespace V1_0
}  // namespace expression
}  // namespace tests
}  // namespace hardware
}  // namespace android
