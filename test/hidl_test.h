#ifndef HIDL_TEST_H_
#define HIDL_TEST_H_

/* NOLINT to suppress missing parentheses warnings about THING. */
#define EACH_SERVER(THING)                               \
    do {                                                 \
        THING<IMemoryTest>("memory");       /* NOLINT */ \
        THING<IChild>("child");             /* NOLINT */ \
        THING<IParent>("parent");           /* NOLINT */ \
        THING<IFetcher>("fetcher");         /* NOLINT */ \
        THING<IBar>("foo");                 /* NOLINT */ \
        THING<IHash>("default");            /* NOLINT */ \
        THING<IGraph>("graph");             /* NOLINT */ \
        THING<IPointer>("pointer");         /* NOLINT */ \
        THING<IMultithread>("multithread"); /* NOLINT */ \
    } while (false)

#endif  // HIDL_TEST_H_
