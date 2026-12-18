/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _ZN7CHBListI9E08045000E6removeEii=0x08045000 _ZN9E08045000aSERKS_=0x080449a8 _ZN7CHBListI9E080451ecE6removeEii=0x080451ec _ZN9E080451ecaSERKS_=0x08044d1c _ZN7CHBListI9E080489bcE6removeEii=0x080489bc _ZN9E080489bcaSERKS_=0x080487d4 _ZN7CHBListIP9E08046c14E6removeEii=0x08046c14 _ZN7CHBListIP9E0804c708E6removeEii=0x0804c708 */
#include "CHBList.h"

struct E08045000 {
    char m_d[8];
    E08045000 &operator=(const E08045000 &);
};
template void CHBList<E08045000>::remove(int first, int last);

struct E080451ec {
    char m_d[16];
    E080451ec &operator=(const E080451ec &);
};
template void CHBList<E080451ec>::remove(int first, int last);

struct E080489bc {
    char m_d[64];
    E080489bc &operator=(const E080489bc &);
};
template void CHBList<E080489bc>::remove(int first, int last);

struct E08046c14;
template void CHBList<E08046c14 *>::remove(int first, int last);

struct E0804c708;
template void CHBList<E0804c708 *>::remove(int first, int last);
