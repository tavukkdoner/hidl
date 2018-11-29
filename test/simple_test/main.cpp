#include <chrono>
#include <iostream>
#include <thread>

#include <android/hardware/camera/provider/2.4/ICameraProvider.h>
#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.1/IServiceManager.h>
#include <hidl/HidlSupport.h>
#include <hidl/ServiceManagement.h>
#include <hwbinder/IPCThreadState.h>

#include <hidl/Static.h>

using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only
using android::sp;
using android::hardware::camera::provider::V2_4::ICameraProvider;
using android::hidl::base::V1_0::IBase;

const std::string kLegacyProviderName("legacy/0");

using std::literals::chrono_literals::operator""s;

void wait() {
    while (getchar() != '\n') continue;
}

void info() {
    for (auto i : details::gBnMap) {
        std::cout << "gBnMap have: " << i.first << std::endl;
    }
    for (auto i : details::gServicePrioMap) {
        std::cout << "gServicePrioMap have: " << i.first.unsafe_get() << std::endl;
    }
}

int main() {
    sp<IBase> camera =
        defaultServiceManager()->get(ICameraProvider::descriptor, kLegacyProviderName);
    // sp<ICameraProvider> camera = ICameraProvider::getService(kLegacyProviderName);
    std::cout << "Got service: " << camera.get() << std::endl;

    info();
    wait();

    camera = nullptr;
    std::cout << "Dropped service." << std::endl;

    info();
    wait();

    IPCThreadState::self()->flushCommands();
    std::cout << "Flushed commands." << std::endl;

    info();
    wait();
}
