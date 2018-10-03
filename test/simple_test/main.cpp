#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <cstdio>
#include <iostream>

#include <android/hidl/allocator/1.0/IAllocator.h>
#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.1/IServiceManager.h>
#include <hidl/HidlSupport.h>
#include <hidl/HidlTransportSupport.h>
#include <hidl/ServiceManagement.h>

using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only
using namespace android;            // don't do this, for non-production repro only

using ::android::hidl::allocator::V1_0::IAllocator;

// This is just a small hal. Type is of no importance for this test.
class A : public IAllocator {
    Return<void> allocate(uint64_t size, allocate_cb _hidl_cb) override {
        (void)size;
        _hidl_cb({}, {});
        return Status::ok();
    }
    Return<void> batchAllocate(uint64_t size, uint64_t count, batchAllocate_cb _hidl_cb) override {
        (void)size;
        (void)count;
        _hidl_cb({}, {});
        return Status::ok();
    }
};

void otherServer() {
    configureRpcThreadpool(1, true);
    std::cout << "Server sleeping for 3s..." << std::endl;
    sleep(3);
    std::cout << "Server registering" << std::endl;
    sp<IAllocator> a = new A;
    auto res = a->registerAsService("fdsa");
    std::cout << "Server registered: " << res << std::endl;
    joinRpcThreadpool();
}

int main() {
    setenv("TREBLE_TESTING_OVERRIDE", "true", true);

    std::cout << "Will you join?" << std::endl;
    std::cout << "* y -> Issue, threads are never started by kernel, will hang forever"
              << std::endl;
    std::cout << "* n -> Thread started by userspace, will succeed" << std::endl;
    std::cout << "[y/n]: " << std::flush;
    bool willJoin = getchar() == 'y';

    if (fork() == 0) {
        otherServer();
        return 0;
    }

    std::cout << "Joining: " << willJoin << std::endl;

    configureRpcThreadpool(1000000, willJoin);

    std::cout << "Main: getting allocator" << std::endl;

    // this is what getService calls into when trying to get a service that is in the manifest
    details::waitForHwService(IAllocator::descriptor, "fdsa");

    std::cout << "Main: successful wait" << std::endl;

    return 0;
}