/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9E08966cb8EC1ERKS1_=0x08966cb8 _Z10hbListCopyI9E08966cb8EvPT_PKS1_i=0x08966c3c _ZN9E08966cb8C1Ev=0x08962dec _ZN9E08966cb8C1ERKS_=0x08963ebc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct E08966cb8 {
    E08966cb8();
    E08966cb8(const E08966cb8 &o);
    ~E08966cb8();
    char m_d[44];
};
template CHBList<E08966cb8>::CHBList(const CHBList &other);
