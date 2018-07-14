#include "C.h"

class D : public C {
    virtual int something() { return 4; }
};

int main() {
    D d;
    (void)d;
    return 0;
}