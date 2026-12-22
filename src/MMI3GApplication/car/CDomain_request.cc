/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDomainHandler.h"
#include "CStarterHandler.h"

extern const CHBTraceInfo tiRequest __asm__("d_09d01eb0");
extern const char sStateReached[] __asm__("s_096aa4c8");
extern const char sSignalResponse[] __asm__("s_096aa528");
extern const char sIteratePackages[] __asm__("s_096aa568");
extern const char sPackagesDetected[] __asm__("s_096aa5a8");
extern const char sPackageIdTooBig[] __asm__("s_096aa5c8");

int CDomain::request(int newState)
{
    CHBTrace t(&tiRequest);
    requested = newState;
    if (newState <= response) {
        t.info(sStateReached, response, newState);
        CDomainRequester *r = &owner->requester;
        r->responseDomain(id, requested);
        setNotification();
        return 0;
    }
    if (state.started == 1) {
        response = newState;
        t.info(sSignalResponse, response, id);
        CDomainRequester *r = &owner->requester;
        r->responseDomain(id, response);
        setNotification();
        return 0;
    }
    int n = ids.count;
    if (n == 0) {
        response = newState;
        t.info(sSignalResponse, response, id);
        CDomainRequester *r = &owner->requester;
        r->responseDomain(id, response);
        setNotification();
        return 0;
    }
    state.pending = 1;
    CStarterHandler *starter = CStarterHandler::getInstance();
    t.info(sIteratePackages, id);
    t.info(sPackagesDetected, n);
    for (int i = 0; i < n; i++) {
        int package = *ids.at(i);
        if (package <= 26)
            starter->startPackage(package);
        else {
            state.pending = 0;
            t.info(sPackageIdTooBig, package, 27);
        }
    }
    return 0;
}
