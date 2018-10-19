#include <iostream>
#include <thread>
#include <vector>

#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.1/IServiceManager.h>
#include <hardware_legacy/power.h>
#include <hidl/HidlSupport.h>

using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only
using android::hidl::manager::V1_0::IServiceManager;

void goCrazy(size_t i) {
    std::string id = "goCrazy_" + std::to_string(i);

    while (true) {
        // std::cout << "Acquiring wake lock " << i << std::endl;
        acquire_wake_lock(PARTIAL_WAKE_LOCK, id.c_str());
        // std::cout << "Releasing wake lock " << i << std::endl;
        release_wake_lock(id.c_str());
    }
}

int main() {
    std::vector<std::thread> threads;
    for (size_t i = 0; i < 100; i++) {
        threads.emplace_back(goCrazy, i);
    }

    for (auto& t : threads) t.join();
}