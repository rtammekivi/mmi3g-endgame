/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CCarHandlerBase0D2Ev=0x080b43a4 _ZN17CCarHandlerBase16D2Ev=0x080857fc _ZTV15CCarHandlerBase=0x0966f0dc _ZN15CCarHandlerBaseD0Ev=0x0885781c _ZN15CCarHandlerBaseD1Ev=0x0885786c _ZN15CCarHandlerBaseD2Ev=0x088578a8 _ZdlPv=0x0807e414 */
#include "CCarHandlerBase.h"

CCarHandlerBase::~CCarHandlerBase()
{
    m_32 = 0;
}
