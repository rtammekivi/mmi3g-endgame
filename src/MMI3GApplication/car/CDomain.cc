/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiPackageState __asm__("d_09d01e8c");
extern const char sPackageUnknown[] __asm__("s_096aa614");

extern const CHBTraceInfo tiUpdate __asm__("d_09d01e98");
extern const char sSignalResponse[] __asm__("s_096aa528");

class CDomainRequester {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void responseDomain(const int &domain, const int &state);
};

struct SDomainOwner {
    char pad[536];
    CDomainRequester requester;
};

struct SDomainState {
    int pending;
    int started;
};

struct CPackageMap {
    int count;
    int *at(int index) __asm__("FUN_0865d038");
    int find(const int &key) __asm__("FUN_0865ff88");
    void set(const int &key, const int &value) __asm__("FUN_086650b4");
};

class CDomain {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int update() __asm__("FUN_088de4fc");
    virtual void responded();
    void setPackageState(int package, int state) __asm__("FUN_088de640");

    int pad[4];
    CPackageMap packages;
    int pad2[6];
    SDomainOwner *owner;
    int id;
    int response;
    int request;
    SDomainState state;
};

void CDomain::setPackageState(int package, int state)
{
    CHBTrace t(&tiPackageState);
    if (packages.find(package) != -1)
        packages.set(package, state);
    else
        t.error(sPackageUnknown, package, id);
    update();
}

int CDomain::update()
{
    CHBTrace t(&tiUpdate);
    int all = 1;
    for (int i = 0; i < packages.count; i++)
        if (*packages.at(i) == 0)
            all = 0;
    if (all == 1)
        state.started = all;
    else
        state.started = 0;
    if (state.started == 1 && state.pending == 1) {
        response = request;
        t.info(sSignalResponse, response, id);
        CDomainRequester *r = &owner->requester;
        r->responseDomain(id, response);
        responded();
        state.pending = 0;
    }
    return 0;
}
