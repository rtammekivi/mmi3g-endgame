/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E0851d2acaSERKS_=0x0851d234 _ZN7CHBListI9E0851d2acE6removeEii=0x0851d2ac _ZN9E08657a18aSERKS_=0x08656880 _ZN7CHBListI9E08657a18E6removeEii=0x08657a18 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBList.h"
struct E0851d2ac {
    E0851d2ac &operator=(const E0851d2ac &o);
    char m_d[476];
};
template void CHBList<E0851d2ac>::remove(int first, int last);

struct E08657a18 {
    E08657a18 &operator=(const E08657a18 &o);
    char m_d[132];
};
template void CHBList<E08657a18>::remove(int first, int last);
