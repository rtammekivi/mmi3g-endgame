/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDomainHandler.h"

extern const CHBTraceInfo tiPackageState __asm__("d_09d01e8c");
extern const char sPackageUnknown[] __asm__("s_096aa614");

extern const CHBTraceInfo tiUpdate __asm__("d_09d01e98");
extern const char sSignalResponse[] __asm__("s_096aa528");

void CDomain::packageStateChanged(int package, int state)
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
        response = requested;
        t.info(sSignalResponse, response, id);
        CDomainRequester *r = &owner->requester;
        r->responseDomain(id, response);
        setNotification();
        state.pending = 0;
    }
    return 0;
}
