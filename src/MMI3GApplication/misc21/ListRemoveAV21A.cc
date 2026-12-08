/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI6E08433E6removeEii=0x084340e8 _ZN7CHBListI6E08439E6removeEii=0x08439ce4 _ZN7CHBListI6E0843aE6removeEii=0x0843abd4 */
#include "CHBList.h"

struct E08433 {
    E08433 &operator=(const E08433 &) __asm__("FUN_08433eb8");
    int m_a;
    int m_b;
};
struct E08439 {
    E08439 &operator=(const E08439 &) __asm__("FUN_08439cb4");
    int m_a;
    int m_b;
};
struct E0843a {
    E0843a &operator=(const E0843a &) __asm__("FUN_0843aba4");
    int m_a;
    int m_b;
    int m_c;
};

template void CHBList<E08433>::remove(int first, int last);
template void CHBList<E08439>::remove(int first, int last);
template void CHBList<E0843a>::remove(int first, int last);
