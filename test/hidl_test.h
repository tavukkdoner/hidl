#ifndef HIDL_TEST_H_
#define HIDL_TEST_H_

template <template<typename Type> class Service>
void runOnEachServer(void) {
    Service<IMemoryTest>::runService("memory");
    Service<IChild>::runService("child");
    Service<IParent>::runService("parent");
    Service<IFetcher>::runService("fetcher");
    Service<IBar>::runService("foo");
    Service<IHash>::runService("default");
    Service<IGraph>::runService("graph");
    Service<IPointer>::runService("pointer");
    Service<IMultithread>::runService("multithread");
}

#endif  // HIDL_TEST_H_
