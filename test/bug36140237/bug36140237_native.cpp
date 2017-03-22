//#define LOG_NDEBUG 0
#define LOG_TAG "bug36140237_native"

#include <android-base/logging.h>

#include <android/hardware/bug36140237/1.0/IAppService.h>

#include <hidl/LegacySupport.h>

#include <hidl/HidlTransportSupport.h>
#include <hidl/Status.h>

#include <strstream>

using ::android::sp;
using ::android::hardware::bug36140237::V1_0::IAppService;
using ::android::hardware::bug36140237::V1_0::IListener;
using ::android::hardware::bug36140237::V1_0::myData;

using ::android::hardware::hidl_array;
using ::android::hardware::hidl_vec;
using ::android::hardware::hidl_string;
using ::android::hardware::configureRpcThreadpool;
using ::android::hardware::defaultPassthroughServiceImplementation;
using ::android::hardware::joinRpcThreadpool;
using ::android::hardware::Return;
using ::android::hardware::Void;

struct MyAppService : public IAppService {
    MyAppService();

    Return<bool> registerToService(const sp<IListener> &listener) override;
    Return<bool> sendData(const myData &data) override;

private:
    sp<IListener> mListener;

    DISALLOW_COPY_AND_ASSIGN(MyAppService);
};

MyAppService::MyAppService() {}

Return<bool> MyAppService::registerToService(const sp<IListener> &listener) {
    LOG(INFO) << "MyAppService::registerToService";

    mListener = listener;

    myData data;
    data.abc = true;
    data.xyz = 666;
    data.listofStrings.resize(4);
    data.listofStrings[0] = "This";
    data.listofStrings[1] = "is";
    data.listofStrings[2] = "a";
    data.listofStrings[3] = "test!";

    Return<void> ret = mListener->onDataReceived(data);
    CHECK(ret.isOk());

    return true;
}

Return<bool> MyAppService::sendData(const myData &data) {
    std::strstream ss;
    ss << "{.abc = " << (data.abc ? "true" : "false")
       << ", .xyz = " << data.xyz
       << ", .listofStrings = [";

    bool first = true;
    for (const auto &s : data.listofStrings) {
        if (!first) {
            ss << ", ";
        } else {
            first = false;
        }
        ss << s;
    }

    ss << "]}" << std::ends;

    LOG(INFO) << "MyAppService::sendData " << ss.str();
    ss.freeze(false);

    return true;
}

int main() {
    using namespace android;

    configureRpcThreadpool(1 /* maxThreads */, true /* callerWillJoin */);

    sp<MyAppService> appService = new MyAppService;
    status_t err = appService->registerAsService();
    CHECK_EQ(err, (status_t)OK);

    joinRpcThreadpool();

    return 0;
}
