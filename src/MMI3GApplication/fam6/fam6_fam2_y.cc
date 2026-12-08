/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E0896d8b0C1Ev=0x08962030 _ZN7CHBListI9E0896d8b0EC1Ei=0x0896d8b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0896d8b0 {
    int m[4];
    E0896d8b0();
    ~E0896d8b0();
};
template <> CHBList<E0896d8b0>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E0896d8b0[m_capacity])), m_default()
{
}
