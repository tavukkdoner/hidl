#include <stdio.h>
#include <unistd.h>
#include <iostream>

#include <android/hidl/allocator/1.0/IAllocator.h>
#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.2/IClientCallback.h>
#include <android/hidl/manager/1.2/IServiceManager.h>
#include <hidl/HidlSupport.h>
#include <hidl/HidlTransportSupport.h>
#include <hidl/HidlTransportUtils.h>

using namespace android;
using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only

using ::android::hidl::allocator::V1_0::IAllocator;
using ::android::hidl::manager::V1_2::IClientCallback;
using ::android::hidl::manager::V1_2::IServiceManager;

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

class Cb : public IClientCallback {
    Return<void> onClients(const sp<IBase>& base, bool clients) override {
        std::cout << "Clients: " << base.get() << " " << (clients ? "true" : "false") << std::endl;

        // we have no clients after having clients at least once
        if (!clients) {
            sp<IServiceManager> manager = defaultServiceManager1_2();

            bool unregister = manager->tryUnregister(IAllocator::descriptor, "asdf", base);

            std::cout << "Unregistration success: " << unregister << std::endl;

            exit(EXIT_SUCCESS);
        }

        return Status::ok();
    }
};

void client() {
    sp<IAllocator> a;
    do {
        a = IAllocator::getService("asdf");
    } while (a == nullptr);
    std::cout << "Got a" << std::endl;
    sleep(3);
    std::cout << "Dropping a" << std::endl;

    // This causes a race because this isn't setup properly as a lazy HAL. Usually though, it won't
    // trigger the callback (because it isn't guaranteed to be long enough)

    do {
        a = IAllocator::getService("asdf");
    } while (a == nullptr);
    std::cout << "Got a" << std::endl;
    sleep(3);
    std::cout << "Dropping a" << std::endl;
}

int main() {
    setenv("TREBLE_TESTING_OVERRIDE", "true", true);

    std::cout << "Start" << std::endl;

    if (fork() == 0) {
        client();
        return EXIT_SUCCESS;
    }

    std::cout << "Configuring threadpool" << std::endl;
    configureRpcThreadpool(1, true /*willJoin*/);

    sp<IServiceManager> manager = defaultServiceManager1_2();

    std::cout << "Init allocator" << std::endl;
    sp<A> a = new A;

    std::cout << "Register as service" << std::endl;
    status_t stat = a->registerAsService("asdf");
    if (stat != OK) {
        std::cout << "Could not register: " << stat << std::endl;
        return EXIT_FAILURE;
    }

    bool unregister = manager->tryUnregister(IAllocator::descriptor, "asdf", a);
    if (!unregister) {
        std::cout << "Could not unregister: " << stat << std::endl;
        return EXIT_FAILURE;
    }

    stat = a->registerAsService("asdf");

    if (stat != OK) {
        std::cout << "Could not register again: " << stat << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "Getting manager" << std::endl;

    std::cout << "Manager: " << details::getDescriptor(manager.get()) << std::endl;

    std::cout << "Register client callback" << std::endl;
    auto ret = manager->registerClientCallback(IAllocator::descriptor, "asdf", a, new Cb);
    if (!ret.withDefault(false)) {
        // if it is okay, then it must be false success return
        std::cout << "failed to register: " << ret.description() << std::endl;
        return EXIT_FAILURE;
    }

    joinRpcThreadpool();
    return EXIT_FAILURE;
}
