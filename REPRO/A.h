#pragma once

struct Parent {
    virtual ~Parent();
};

struct A : public virtual Parent {
#ifdef INCLUDE_TO_REPRO
    virtual ~A() override;
#endif

    virtual int something();
};