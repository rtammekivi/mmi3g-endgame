/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN12CRBDiagTimerC1EP19CRBDiagBlockFactoryPKcS3_=0x093ad230 _ZTV12CRBDiagTimer=0x09a25318 _ZN12CRBDiagTimer4ImplC1EP19CRBDiagBlockFactoryPS_=0x093ad1c0 */
#include "CRBDiagTimer.h"

extern const char textTimer[] __asm__("s_09a254dc");

CRBDiagTimer::CRBDiagTimer(CRBDiagBlockFactory *factory, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textTimer, 3, processor)
    , m_impl(0)
{
    m_impl = new Impl(factory, this);
}
