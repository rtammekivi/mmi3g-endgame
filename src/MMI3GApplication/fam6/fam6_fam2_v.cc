/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN7CHBListI9R087da688E6removeEii=0x087da688 _ZN7CHBListI9R08886420E6removeEii=0x08886420 _ZN7CHBListI9R089a8a28E6removeEii=0x089a8a28 _ZN7CHBListI9R089d2dbcE6removeEii=0x089d2dbc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBList.h"
struct R087da688 {
    R087da688 &operator=(const R087da688 &e) __asm__("FUN_087d9538");
    char m_d[20];
};
template void CHBList<R087da688>::remove(int first, int last);

#include "CHBList.h"
struct R08886420 {
    R08886420 &operator=(const R08886420 &e) __asm__("FUN_0887da08");
    char m_d[36];
};
template void CHBList<R08886420>::remove(int first, int last);

#include "CHBList.h"
struct R089a8a28 {
    R089a8a28 &operator=(const R089a8a28 &e) __asm__("FUN_089a87e8");
    char m_d[28];
};
template void CHBList<R089a8a28>::remove(int first, int last);

#include "CHBList.h"
struct R089d2dbc {
    R089d2dbc &operator=(const R089d2dbc &e) __asm__("FUN_089d2750");
    char m_d[28];
};
template void CHBList<R089d2dbc>::remove(int first, int last);
