/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9R085436d8E6removeEii=0x085436d8 _ZN7CHBListI9R0854a07cE6removeEii=0x0854a07c _ZN7CHBListI9R0855d958E6removeEii=0x0855d958 _ZN7CHBListI9R0855db7cE6removeEii=0x0855db7c _ZN7CHBListI9R0856cedcE6removeEii=0x0856cedc _ZN7CHBListI9R08577a74E6removeEii=0x08577a74 _ZN7CHBListI9R085eecd0E6removeEii=0x085eecd0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBList.h"
struct R085436d8 {
    R085436d8 &operator=(const R085436d8 &e) __asm__("FUN_08543344");
    char m_d[40];
};
template void CHBList<R085436d8>::remove(int first, int last);

#include "CHBList.h"
struct R0854a07c {
    R0854a07c &operator=(const R0854a07c &e) __asm__("FUN_0854a054");
    char m_d[12];
};
template void CHBList<R0854a07c>::remove(int first, int last);

#include "CHBList.h"
struct R0855d958 {
    R0855d958 &operator=(const R0855d958 &e) __asm__("FUN_0855d23c");
    char m_d[44];
};
template void CHBList<R0855d958>::remove(int first, int last);

#include "CHBList.h"
struct R0855db7c {
    R0855db7c &operator=(const R0855db7c &e) __asm__("FUN_0855db40");
    char m_d[20];
};
template void CHBList<R0855db7c>::remove(int first, int last);

#include "CHBList.h"
struct R0856cedc {
    R0856cedc &operator=(const R0856cedc &e) __asm__("FUN_08d65c50");
    char m_d[28];
};
template void CHBList<R0856cedc>::remove(int first, int last);

#include "CHBList.h"
struct R08577a74 {
    R08577a74 &operator=(const R08577a74 &e) __asm__("FUN_0856ab48");
    char m_d[116];
};
template void CHBList<R08577a74>::remove(int first, int last);

#include "CHBList.h"
struct R085eecd0 {
    R085eecd0 &operator=(const R085eecd0 &e) __asm__("FUN_085eeca8");
    char m_d[44];
};
template void CHBList<R085eecd0>::remove(int first, int last);
