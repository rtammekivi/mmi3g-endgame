/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9E0870da14EC1ERKS1_=0x0870da14 _Z10hbListCopyI9E0870da14EvPT_PKS1_i=0x08578f44 _ZN9E0870da14C1Ev=0x08574618 _ZN9E0870da14C1ERKS_=0x0870cfdc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct E0870da14 {
    E0870da14();
    E0870da14(const E0870da14 &o);
    ~E0870da14();
    char m_d[124];
};
template CHBList<E0870da14>::CHBList(const CHBList &other);
