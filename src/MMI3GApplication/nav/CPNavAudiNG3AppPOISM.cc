/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN11CNavIntPairC1Ev=0x08560a74 _Z10hbListCopyI11CNavIntPairEvPT_PKS1_i=0x08566804 _ZN7CHBListI11CNavIntPairE6insertEiiPKS0_=0x08566864 _Z10hbListCopyI11CNavIntQuadEvPT_PKS1_i=0x0856a338 _ZN7CHBListI11CNavIntQuadE7reserveEi=0x08576aa4 _ZN14CSystemFscListC1Ev=0x08099b5c _ZN14CSystemFscListD1Ev=0x080728e0 _ZN16CGMapTrafficAreaC1Ev=0x08d65b54 _ZN16CGMapTrafficAreaD1Ev=0x0811175c _ZN20CPNavAudiNG3AppPOISMC1EP12CGNavAppImpliiiiiRK9CHBStringi=0x0856f618 _ZTV20CPNavAudiNG3AppPOISM=0x09563bb8 _ZN13CGNavAppPOISMC2EP12CGNavAppImpliiiiiRK9CHBStringi=0x0814194c */
#include "CPNavAudiNG3AppPOISM.h"

int CPNavAudiNG3AppPOISM::isSpellable()
{
    int isValueSpellable = 0;
    if (m_state.m_currentLD.entry(m_state.m_currentLD.size() - 1).getCriterion() == NAV_LD_VALUE
        && !getValueListSortOrder())
        isValueSpellable = 1;
    return isValueSpellable;
}

CPNavAudiNG3AppPOISM::CPNavAudiNG3AppPOISM(CGNavAppImpl *ctrl, int narrowList, int enableValueCount,
                                           int handleNameRotation, int a, int b, const CHBString &wildcard,
                                           int pageSize)
    : CGNavAppPOISM(ctrl, narrowList, enableValueCount, handleNameRotation, a, b, wildcard, pageSize)
{
}
