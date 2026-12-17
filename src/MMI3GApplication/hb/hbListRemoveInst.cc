/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R087b04ecE6removeEii=0x087b04ec _ZN7CHBListI9R087b3400E6removeEii=0x087b3400 _ZN7CHBListI9R087b5840E6removeEii=0x087b5840 _ZN7CHBListI9R084395c4E6removeEii=0x084395c4 */
#include "CHBList.h"

struct R087b04ec {
    R087b04ec &operator=(const R087b04ec &e) __asm__("FUN_087b04bc");
    char m_d[16];
};

struct R087b3400 {
    R087b3400 &operator=(const R087b3400 &e) __asm__("FUN_087b330c");
    char m_d[104];
};

struct R087b5840 {
    R087b5840 &operator=(const R087b5840 &e) __asm__("FUN_087b457c");
    char m_d[20];
};

struct R084395c4 {
    R084395c4 &operator=(const R084395c4 &e) __asm__("FUN_084395a8");
    char m_d[8];
};

template void CHBList<R087b04ec>::remove(int first, int last);
template void CHBList<R087b3400>::remove(int first, int last);
template void CHBList<R087b5840>::remove(int first, int last);
template void CHBList<R084395c4>::remove(int first, int last);
