/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiDomainHandler __asm__("d_09d01f0c");
extern char domainHandlerLock __asm__("d_09d01ee0");
extern const CHBTraceInfo tiRequestDomain __asm__("d_09d01ef4");
extern const char sRequestDomain[] __asm__("s_096aa970");
extern const char sDomainsImplicit[] __asm__("s_096aa998");
extern const char sDomainUnknown[] __asm__("s_096aa9e4");

void hbLock(const void *m) __asm__("FUN_0807c6b4");
void hbUnlock(const void *m) __asm__("FUN_0807c6cc");
void *hbAlloc(unsigned size) __asm__("FUN_0807e738");
int hbAtExit(void (*fn)()) __asm__("FUN_0804bfac");

struct SLock {
    const void *m;
    SLock(const void *m_) : m(m_) { hbLock(m_); }
    ~SLock() { hbUnlock(m); }
};

class CDomain {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int request(int state);
};

struct CDomainMap {
    int find(const int &key) __asm__("FUN_088defec");
    CDomain **at(int index) __asm__("FUN_088dec34");
};

struct CDomainHandler {
    static CDomainHandler *getInstance(int arg) __asm__("FUN_088dedf0");
    static void destroy() __asm__("FUN_088deb08");
    void construct(int arg) __asm__("FUN_088deda0");
    int constructDomains() __asm__("FUN_088df450");
    void requestDomain(int domain, int state) __asm__("FUN_088df748");

    int m_0;
    CDomainMap domains;
    int pad[7];
    int constructed;
};

extern CDomainHandler *domainHandler __asm__("d_09a502e4");

CDomainHandler *CDomainHandler::getInstance(int arg)
{
    CHBTrace t(&tiDomainHandler);
    SLock lk(&domainHandlerLock);
    if (!domainHandler) {
        CDomainHandler *p = (CDomainHandler *)hbAlloc(40);
        if (p)
            p->construct(arg);
        domainHandler = p;
        hbAtExit(destroy);
    }
    return domainHandler;
}

void CDomainHandler::requestDomain(int domain, int state)
{
    CHBTrace t(&tiRequestDomain);
    t.info(sRequestDomain, domain, state);
    if (!constructed) {
        t.info(sDomainsImplicit);
        constructDomains();
    }
    int i = domains.find(domain);
    if (i != -1)
        (*domains.at(i))->request(state);
    else
        t.error(sDomainUnknown, domain);
}
