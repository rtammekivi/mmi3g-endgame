/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08545b84C1Ev=0x08544de4 _ZN9E08545b84D1Ev=0x08544564 _Z10hbListCopyI9E08545b84EvPT_PKS1_i=0x085459b8 _ZN7CHBListI9E08545b84E7squeezeEv=0x08545b84 _ZN9E0867d940C1Ev=0x08609ac0 _ZN9E0867d940D1Ev=0x08609ae0 _Z10hbListCopyI9E0867d940EvPT_PKS1_i=0x0860eb30 _ZN7CHBListI9E0867d940E7squeezeEv=0x0867d940 _ZN9E086c80a4C1Ev=0x086c79cc _ZN9E086c80a4D1Ev=0x08609ae0 _Z10hbListCopyI9E086c80a4EvPT_PKS1_i=0x086c7e84 _ZN7CHBListI9E086c80a4E7squeezeEv=0x086c80a4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct E08545b84 {
    E08545b84();
    ~E08545b84();
    char m_d[44];
};
template void CHBList<E08545b84>::squeeze();

#include "CHBList.h"
struct E0867d940 {
    E0867d940();
    ~E0867d940();
    char m_d[12];
};
template void CHBList<E0867d940>::squeeze();

#include "CHBList.h"
struct E086c80a4 {
    E086c80a4();
    ~E086c80a4();
    char m_d[24];
};
template void CHBList<E086c80a4>::squeeze();
