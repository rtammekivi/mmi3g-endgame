/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9E085767ecEC1ERKS1_=0x085767ec _Z10hbListCopyI9E085767ecEvPT_PKS1_i=0x0857678c _Znaj=0x0807e760 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBList.h"
struct E085767ec {
    int a, b;
};
template CHBList<E085767ec>::CHBList(const CHBList<E085767ec> &);
