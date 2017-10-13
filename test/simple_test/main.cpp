#include <iostream>
#include <map>

#include <android/hidl/manager/1.0/IServiceNotification.h>
#include <android/hidl/manager/1.1/IServiceManager.h>
#include <asdf/1.0/IFoo.h>
#include <asdf/1.0/IToken.h>
#include <hidl/HidlSupport.h>
#include <hidl/HidlTransportSupport.h>

using namespace android;            // don't do this, for non-production repro only
using namespace android::hidl;      // don't do this, for non-production repro only
using namespace android::hardware;  // don't do this, for non-production repro only
using namespace asdf::V1_0;         // don't do this, for non-production repro only

struct Value {
    sp<IToken> token;
    sp<IBinder> binder;
};

struct MyToken : public IToken {};
struct MyFoo : public IFoo {
    struct DeathRecipient : public hidl_death_recipient {
        DeathRecipient(MyFoo* foo) : mFoo(foo) {}

        void serviceDied(uint64_t cookie, const ::android::wp<IBase>& who) override {
            std::cout << "on service died: " << cookie << " " << who.unsafe_get();

            IBinder* binder = reinterpret_cast<IBinder*>(cookie);
            mFoo->releaseInternal(binder);
        }

        MyFoo* mFoo;
    };

    // MyFoo() : mDeathRecipient(new DeathRecipient(this)) {}
    // sp<DeathRecipient> mDeathRecipient;

    MyFoo() : mDeathRecipient(this) {}
    DeathRecipient mDeathRecipient;

    std::map<IBinder*, Value> mMap;

    void releaseInternal(IBinder* binder) { mMap.erase(binder); }

    Return<void> set(const sp<IToken>& token) override {
        ::android::sp<IBinder> binder = android::hardware::toBinder<IToken>(token);
        uint64_t cookie = reinterpret_cast<uint64_t>(binder.get());
        // token->linkToDeath(mDeathRecipient, cookie);
        token->linkToDeath(&mDeathRecipient, cookie);

        mMap[binder.get()] = Value{
            .token = token,
            .binder = binder,
        };

        return Status::ok();
    }
    Return<void> unset(const sp<IToken>& token) override {
        ::android::sp<IBinder> binder = android::hardware::toBinder<IToken>(token);
        releaseInternal(binder.get());

        return Status::ok();
    }
};

void client() {
    std::cout << "client wait" << std::endl;
    details::waitForHwService(IFoo::descriptor, "default");

    sp<IFoo> foo = IFoo::getService("default");
    std::cout << "client get " << foo.get() << std::endl;

    sp<IToken> token = new MyToken;
    std::cout << "client token made" << std::endl;

    foo->set(token);
    std::cout << "client set" << std::endl;

    foo->set(token);
    std::cout << "client set" << std::endl;

    foo->set(token);
    std::cout << "client set" << std::endl;

    foo->unset(token);
    std::cout << "client unset" << std::endl;
}

int main() {
    setenv("TREBLE_TESTING_OVERRIDE", "true", true);

    if (fork() == 0) {
        client();
        return 0;
    }

    std::cout << "server start" << std::endl;
    configureRpcThreadpool(1, true /*willJoin*/);
    sp<IFoo> foo = new MyFoo;
    std::cout << "server made" << std::endl;
    if (OK != foo->registerAsService()) return 1;
    std::cout << "server registered" << std::endl;
    joinRpcThreadpool();

    return 0;
}
