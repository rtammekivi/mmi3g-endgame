/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CHBStubBaseC2EPKci=0x0806f134 _ZTV20CGHydraInterfaceStub=0x0980a9e0 _ZN7CHBListI11CGLayerInfoEC1Ev=0x08c87b04 _ZN20CGHydraInterfaceStubC2Ev=0x08c87c90 */
#include "CGHydraInterfaceStub.h"

extern const char hydraInterfaceName[] __asm__("s_0980aa74");

CGHydraInterfaceStub::CGHydraInterfaceStub()
    : CHBStubBase(hydraInterfaceName, 29),
      m_layersState(Unset),
      m_positionState(Unset),
      m_rangeState(Unset),
      m_errorState(Unset),
      m_scaleState(Unset)
{
}
