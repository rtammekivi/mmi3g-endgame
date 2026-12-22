/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CHBTimerManagerLocal=0x093d7a48 _ZN18CHBThreadLocalBaseD2Ev=0x080830c8 _ZN20CHBTimerManagerLocalC1Ev=0x08094798 _ZN20CHBTimerManagerLocalD1Ev=0x080947bc _ZN20CHBTimerManagerLocalD0Ev=0x08094838 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBThreadLocalBase.h"

class CHBTimerManagerLocal : public CHBThreadLocalBase {
public:
    CHBTimerManagerLocal();
    virtual ~CHBTimerManagerLocal();
};

CHBTimerManagerLocal::~CHBTimerManagerLocal()
{
}

extern CHBTimerManagerLocal timerManager __asm__("d_09a6b88c");

void staticInitHBTimerManagerLocal(int initialize, int priority) __asm__("FUN_080947dc");

void staticInitHBTimerManagerLocal(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&timerManager) CHBTimerManagerLocal;
    if (int now = priority == 0xffff && initialize == 0)
        timerManager.CHBTimerManagerLocal::~CHBTimerManagerLocal();
}
