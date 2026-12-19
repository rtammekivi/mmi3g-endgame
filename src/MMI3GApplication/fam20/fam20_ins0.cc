/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08688ff4C1Ei=0x086878f4 _ZN9E08688ff4D1Ev=0x086881dc _Z10hbListCopyI9E08688ff4EvPT_PKS1_i=0x08688734 _ZN7CHBListI9E08688ff4E6insertEiiPKS0_=0x08688ff4 _ZN9E0868ebc0C1Ei=0x0868d958 _ZN9E0868ebc0D1Ev=0x0868db58 _Z10hbListCopyI9E0868ebc0EvPT_PKS1_i=0x0868df68 _ZN7CHBListI9E0868ebc0E6insertEiiPKS0_=0x0868ebc0 _ZN9E0868ed50C1Ei=0x0868d968 _ZN9E0868ed50D1Ev=0x0868d9b0 _Z10hbListCopyI9E0868ed50EvPT_PKS1_i=0x0868def0 _ZN7CHBListI9E0868ed50E6insertEiiPKS0_=0x0868ed50 _ZN9E086906d4C1Ei=0x0868f45c _ZN9E086906d4D1Ev=0x0868f65c _Z10hbListCopyI9E086906d4EvPT_PKS1_i=0x0868fa6c _ZN7CHBListI9E086906d4E6insertEiiPKS0_=0x086906d4 _ZN9E08690864C1Ei=0x0868f46c _ZN9E08690864D1Ev=0x0868f4b4 _Z10hbListCopyI9E08690864EvPT_PKS1_i=0x0868f9f4 _ZN7CHBListI9E08690864E6insertEiiPKS0_=0x08690864 _ZN9E08694864C1Ei=0x086928d8 _ZN9E08694864D1Ev=0x086928e8 _Z10hbListCopyI9E08694864EvPT_PKS1_i=0x08693464 _ZN7CHBListI9E08694864E6insertEiiPKS0_=0x08694864 _ZN9E08694a70C1Ei=0x0869280a _ZN9E08694a70D1Ev=0x08692dd8 _Z10hbListCopyI9E08694a70EvPT_PKS1_i=0x08693308 _ZN7CHBListI9E08694a70E6insertEiiPKS0_=0x08694a70 _ZN9E08694c00C1Ei=0x08692884 _ZN9E08694c00D1Ev=0x08692894 _Z10hbListCopyI9E08694c00EvPT_PKS1_i=0x08693290 _ZN7CHBListI9E08694c00E6insertEiiPKS0_=0x08694c00 _ZN9E08694e24C1Ei=0x08692848 _ZN9E08694e24D1Ev=0x08692a34 _Z10hbListCopyI9E08694e24EvPT_PKS1_i=0x08693218 _ZN7CHBListI9E08694e24E6insertEiiPKS0_=0x08694e24 _ZN9E08697648C1Ei=0x086956b0 _ZN9E08697648D1Ev=0x086956c0 _Z10hbListCopyI9E08697648EvPT_PKS1_i=0x0869623c _ZN7CHBListI9E08697648E6insertEiiPKS0_=0x08697648 _ZN9E08697854C1Ei=0x086955e2 _ZN9E08697854D1Ev=0x08695bb0 _Z10hbListCopyI9E08697854EvPT_PKS1_i=0x086960e0 _ZN7CHBListI9E08697854E6insertEiiPKS0_=0x08697854 _ZN9E086979e4C1Ei=0x0869565c _ZN9E086979e4D1Ev=0x0869566c _Z10hbListCopyI9E086979e4EvPT_PKS1_i=0x08696068 _ZN7CHBListI9E086979e4E6insertEiiPKS0_=0x086979e4 _ZN9E08697c08C1Ei=0x08695620 _ZN9E08697c08D1Ev=0x0869580c _Z10hbListCopyI9E08697c08EvPT_PKS1_i=0x08695ff0 _ZN7CHBListI9E08697c08E6insertEiiPKS0_=0x08697c08 _ZN9E086e1df0C1Ei=0x086e1c40 _ZN9E086e1df0D1Ev=0x086df74c _Z10hbListCopyI9E086e1df0EvPT_PKS1_i=0x086e1d78 _ZN7CHBListI9E086e1df0E6insertEiiPKS0_=0x086e1df0 _ZN9E086e20a4C1Ei=0x086df714 _ZN9E086e20a4D1Ev=0x086df858 _Z10hbListCopyI9E086e20a4EvPT_PKS1_i=0x086e0278 _ZN7CHBListI9E086e20a4E6insertEiiPKS0_=0x086e20a4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */

#include "CHBList.h"
struct E08688ff4 {
    E08688ff4(int v = 0);
    ~E08688ff4();
    E08688ff4 &operator=(const E08688ff4 &e) __asm__("FUN_08688210");
    char m_d[4];
};
template void CHBList<E08688ff4>::insert(int index, int n, const E08688ff4 *values);

#include "CHBList.h"
struct E0868ebc0 {
    E0868ebc0(int v = 0);
    ~E0868ebc0();
    E0868ebc0 &operator=(const E0868ebc0 &e) __asm__("FUN_0868dcd8");
    char m_d[4];
};
template void CHBList<E0868ebc0>::insert(int index, int n, const E0868ebc0 *values);

#include "CHBList.h"
struct E0868ed50 {
    E0868ed50(int v = 0);
    ~E0868ed50();
    E0868ed50 &operator=(const E0868ed50 &e) __asm__("FUN_0868d9e4");
    char m_d[4];
};
template void CHBList<E0868ed50>::insert(int index, int n, const E0868ed50 *values);

#include "CHBList.h"
struct E086906d4 {
    E086906d4(int v = 0);
    ~E086906d4();
    E086906d4 &operator=(const E086906d4 &e) __asm__("FUN_0868f7dc");
    char m_d[4];
};
template void CHBList<E086906d4>::insert(int index, int n, const E086906d4 *values);

#include "CHBList.h"
struct E08690864 {
    E08690864(int v = 0);
    ~E08690864();
    E08690864 &operator=(const E08690864 &e) __asm__("FUN_0868f4e8");
    char m_d[4];
};
template void CHBList<E08690864>::insert(int index, int n, const E08690864 *values);

#include "CHBList.h"
struct E08694864 {
    E08694864(int v = 0);
    ~E08694864();
    E08694864 &operator=(const E08694864 &e) __asm__("FUN_08692b64");
    char m_d[4];
};
template void CHBList<E08694864>::insert(int index, int n, const E08694864 *values);

#include "CHBList.h"
struct E08694a70 {
    E08694a70(int v = 0);
    ~E08694a70();
    E08694a70 &operator=(const E08694a70 &e) __asm__("FUN_08692eb0");
    char m_d[4];
};
template void CHBList<E08694a70>::insert(int index, int n, const E08694a70 *values);

#include "CHBList.h"
struct E08694c00 {
    E08694c00(int v = 0);
    ~E08694c00();
    E08694c00 &operator=(const E08694c00 &e) __asm__("FUN_08692ad8");
    char m_d[4];
};
template void CHBList<E08694c00>::insert(int index, int n, const E08694c00 *values);

#include "CHBList.h"
struct E08694e24 {
    E08694e24(int v = 0);
    ~E08694e24();
    E08694e24 &operator=(const E08694e24 &e) __asm__("FUN_08692a68");
    char m_d[4];
};
template void CHBList<E08694e24>::insert(int index, int n, const E08694e24 *values);

#include "CHBList.h"
struct E08697648 {
    E08697648(int v = 0);
    ~E08697648();
    E08697648 &operator=(const E08697648 &e) __asm__("FUN_0869593c");
    char m_d[4];
};
template void CHBList<E08697648>::insert(int index, int n, const E08697648 *values);

#include "CHBList.h"
struct E08697854 {
    E08697854(int v = 0);
    ~E08697854();
    E08697854 &operator=(const E08697854 &e) __asm__("FUN_08695c88");
    char m_d[4];
};
template void CHBList<E08697854>::insert(int index, int n, const E08697854 *values);

#include "CHBList.h"
struct E086979e4 {
    E086979e4(int v = 0);
    ~E086979e4();
    E086979e4 &operator=(const E086979e4 &e) __asm__("FUN_086958b0");
    char m_d[4];
};
template void CHBList<E086979e4>::insert(int index, int n, const E086979e4 *values);

#include "CHBList.h"
struct E08697c08 {
    E08697c08(int v = 0);
    ~E08697c08();
    E08697c08 &operator=(const E08697c08 &e) __asm__("FUN_08695840");
    char m_d[4];
};
template void CHBList<E08697c08>::insert(int index, int n, const E08697c08 *values);

#include "CHBList.h"
struct E086e1df0 {
    E086e1df0(int v = 0);
    ~E086e1df0();
    E086e1df0 &operator=(const E086e1df0 &e) __asm__("FUN_086e1c64");
    char m_d[4];
};
template void CHBList<E086e1df0>::insert(int index, int n, const E086e1df0 *values);

#include "CHBList.h"
struct E086e20a4 {
    E086e20a4(int v = 0);
    ~E086e20a4();
    E086e20a4 &operator=(const E086e20a4 &e) __asm__("FUN_086e022c");
    char m_d[4];
};
template void CHBList<E086e20a4>::insert(int index, int n, const E086e20a4 *values);
