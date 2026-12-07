/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R08989120E6removeEii=0x08989120 _ZN7CHBListI9E08989028EC1Ei=0x08989028 _ZN9E08989028C1Ev=0x0898887a _Znaj=0x0807e760 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct R08989120 {
    R08989120 &operator=(const R08989120 &e) __asm__("FUN_08988850");
    char m_d[8];
};

template void CHBList<R08989120>::remove(int first, int last);

struct E08989028 {
    char m_d[8];
    E08989028();
};

template <> CHBList<E08989028>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new E08989028[m_capacity])), m_default()
{
}
