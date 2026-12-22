/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CMostDispatcherLocal=0x093d3824 _ZN18CHBThreadLocalBaseD2Ev=0x080830c8 _ZN20CMostDispatcherLocalC1Ev=0x08063db8 _ZN20CMostDispatcherLocalD1Ev=0x080640f0 _ZN20CMostDispatcherLocalD0Ev=0x0806416c _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBThreadLocalBase.h"

class CMostDispatcherLocal : public CHBThreadLocalBase {
public:
    CMostDispatcherLocal();
    virtual ~CMostDispatcherLocal();
};

CMostDispatcherLocal::~CMostDispatcherLocal()
{
}

extern CMostDispatcherLocal mostDispatcher __asm__("d_09a6af60");

void staticInitMostDispatcherLocal(int initialize, int priority) __asm__("FUN_08064110");

void staticInitMostDispatcherLocal(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&mostDispatcher) CMostDispatcherLocal;
    if (int now = priority == 0xffff && initialize == 0)
        mostDispatcher.CMostDispatcherLocal::~CMostDispatcherLocal();
}
