#include <iostream>

#include <dlfcn.h>

#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.1/IServiceManager.h>
#include <hidl/HidlSupport.h>

using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only

int main() {
    const std::string power0 = "android.hardware.power@1.0.so";
    const std::string power1 = "android.hardware.power@1.1.so";

    std::cout << "Dlopen" << std::endl;
    void* handleC = dlopen(power1.c_str(), 0);

    std::cout << "Dlopen" << std::endl;
    void* handleA = dlopen(power0.c_str(), 0);
    std::cout << "Dlclose " << dlclose(handleA) << std::endl;

    std::cout << "Dlopen" << std::endl;
    void* handleB = dlopen(power0.c_str(), 0);
    std::cout << "Dlclose " << dlclose(handleB) << std::endl;

    std::cout << "Dlclose " << dlclose(handleC) << std::endl;

    std::cout << "done" << std::endl;
}
