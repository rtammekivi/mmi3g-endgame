/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: atexit=0x0804bfac _ZN12CServiceListC1Ev=0x08073e7c _ZN12CServiceListD1Ev=0x0804d504 _ZGVZ9resetLinkP9SLinkHostE8services=0x09cff600 _ZZ9resetLinkP9SLinkHostE8services=0x09cff620 __tcf_0=0x0887d538 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"

class CServiceList {
public:
    CServiceList();
    ~CServiceList();
    int data[3];
};

struct SLink {
    void (**vt)(SLink *);
};

struct SLinkHost {
    char pad[0x1a4];
    SLink *link;
};

extern const char sLinkName[] __asm__("s_0968138c");
int unregisterLink(SLink *link, const CHBString &name, const CServiceList &services) __asm__("FUN_0887f664");
void announceLink(SLinkHost *self, const int &state, const CServiceList &services) __asm__("FUN_0887db9c");
void resetLink(SLinkHost *self) __asm__("FUN_0887f7d8");

void resetLink(SLinkHost *self)
{
    static CServiceList services;
    unregisterLink(self->link, CHBString(sLinkName), services);
    self->link->vt[4](self->link);
    self->link = 0;
    announceLink(self, 0, services);
}
