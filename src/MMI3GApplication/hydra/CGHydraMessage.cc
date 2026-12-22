/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CGHydraMessageC1ERKiRKS_=0x08c8b44c */
#include "CGHydraInterface.h"

CGHydraMessage *CGHydraMessage::copy(const CGHydraMessage &other, const int &address)
{
    return new CGHydraMessage(address, other);
}
