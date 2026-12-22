/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV23CMostConfigManagerLocal=0x093d3890 _ZN18CHBThreadLocalBaseD2Ev=0x080830c8 _ZN23CMostConfigManagerLocalC1Ev=0x08064338 _ZN23CMostConfigManagerLocalD1Ev=0x080657e8 _ZN23CMostConfigManagerLocalD0Ev=0x08065864 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBThreadLocalBase.h"

class CMostConfigManagerLocal : public CHBThreadLocalBase {
public:
    CMostConfigManagerLocal();
    virtual ~CMostConfigManagerLocal();
};

CMostConfigManagerLocal::~CMostConfigManagerLocal()
{
}

extern CMostConfigManagerLocal mostConfigManager __asm__("d_09a6af70");

void staticInitMostConfigManagerLocal(int initialize, int priority) __asm__("FUN_08065808");

void staticInitMostConfigManagerLocal(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&mostConfigManager) CMostConfigManagerLocal;
    if (int now = priority == 0xffff && initialize == 0)
        mostConfigManager.CMostConfigManagerLocal::~CMostConfigManagerLocal();
}
