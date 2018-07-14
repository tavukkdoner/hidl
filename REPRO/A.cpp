#include "A.h"

Parent::~Parent() {
    // this is a concrete implementation of the virtual destructor
}

#ifdef INCLUDE_TO_REPRO
A::~A() {
    // added concrete implementation
}
#endif

int A::something() {
    return 1;
}
