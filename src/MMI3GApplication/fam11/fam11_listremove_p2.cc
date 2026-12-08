/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9R08662078E6removeEii=0x08662078 _ZN7CHBListI9R08662288E6removeEii=0x08662288 _ZN7CHBListI9R08662708E6removeEii=0x08662708 _ZN7CHBListI9R08662834E6removeEii=0x08662834 _ZN7CHBListI9R08662920E6removeEii=0x08662920 _ZN7CHBListI9R08662a0cE6removeEii=0x08662a0c _ZN7CHBListI9R08662ddcE6removeEii=0x08662ddc _ZN7CHBListI9R08662e6cE6removeEii=0x08662e6c */
#include "CHBList.h"

struct R08662078 {
    R08662078 &operator=(const R08662078 &e) __asm__("FUN_08121278");
    char m_d[8];
};

template void CHBList<R08662078>::remove(int first, int last);

struct R08662288 {
    R08662288 &operator=(const R08662288 &e) __asm__("FUN_0865bce0");
    char m_d[16];
};

template void CHBList<R08662288>::remove(int first, int last);

struct R08662708 {
    R08662708 &operator=(const R08662708 &e) __asm__("FUN_0865bf96");
    char m_d[8];
};

template void CHBList<R08662708>::remove(int first, int last);

struct R08662834 {
    R08662834 &operator=(const R08662834 &e) __asm__("FUN_0865bf42");
    char m_d[8];
};

template void CHBList<R08662834>::remove(int first, int last);

struct R08662920 {
    R08662920 &operator=(const R08662920 &e) __asm__("FUN_0865bf0a");
    char m_d[8];
};

template void CHBList<R08662920>::remove(int first, int last);

struct R08662a0c {
    R08662a0c &operator=(const R08662a0c &e) __asm__("FUN_0865bece");
    char m_d[8];
};

template void CHBList<R08662a0c>::remove(int first, int last);

struct R08662ddc {
    R08662ddc &operator=(const R08662ddc &e) __asm__("FUN_0865bf26");
    char m_d[8];
};

template void CHBList<R08662ddc>::remove(int first, int last);

struct R08662e6c {
    R08662e6c &operator=(const R08662e6c &e) __asm__("FUN_0865bf7a");
    char m_d[8];
};

template void CHBList<R08662e6c>::remove(int first, int last);

