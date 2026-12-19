/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9E08169dc8C1Ev=0x08d663f4 _Z10hbListCopyI9E08169dc8EvPT_PKS1_i=0x08116850 _ZN7CHBListI9E08169dc8E7reserveEi=0x08169dc8 _ZN9E086f698cC1Ev=0x086f5f84 _Z10hbListCopyI9E086f698cEvPT_PKS1_i=0x086f60fc _ZN7CHBListI9E086f698cE7reserveEi=0x086f698c _ZN9E08734b4cC1Ev=0x0907bbfc _Z10hbListCopyI9E08734b4cEvPT_PKS1_i=0x08732f70 _ZN7CHBListI9E08734b4cE7reserveEi=0x08734b4c _ZN9E08734da8C1Ev=0x0907bcd8 _Z10hbListCopyI9E08734da8EvPT_PKS1_i=0x0873320c _ZN7CHBListI9E08734da8E7reserveEi=0x08734da8 _ZN9E088b8e94C1Ev=0x09077094 _Z10hbListCopyI9E088b8e94EvPT_PKS1_i=0x088b8e18 _ZN7CHBListI9E088b8e94E7reserveEi=0x088b8e94 _ZN9E089a6338C1Ev=0x0907c4b8 _Z10hbListCopyI9E089a6338EvPT_PKS1_i=0x089a62d8 _ZN7CHBListI9E089a6338E7reserveEi=0x089a6338 _ZN9E089a68d4C1Ev=0x0907c540 _Z10hbListCopyI9E089a68d4EvPT_PKS1_i=0x089a6874 _ZN7CHBListI9E089a68d4E7reserveEi=0x089a68d4 _ZN9E08d0c174C1Ev=0x08d0b728 _Z10hbListCopyI9E08d0c174EvPT_PKS1_i=0x08d0c10c _ZN7CHBListI9E08d0c174E7reserveEi=0x08d0c174 _ZN9E08d2192cC1Ev=0x08d21756 _Z10hbListCopyI9E08d2192cEvPT_PKS1_i=0x08d218cc _ZN7CHBListI9E08d2192cE7reserveEi=0x08d2192c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBList.h"
struct E08169dc8 {
    E08169dc8();
    char m_d[16];
};
template void CHBList<E08169dc8>::reserve(int n);

struct E086f698c {
    E086f698c();
    char m_d[16];
};
template void CHBList<E086f698c>::reserve(int n);

struct E08734b4c {
    E08734b4c();
    char m_d[8];
};
template void CHBList<E08734b4c>::reserve(int n);

struct E08734da8 {
    E08734da8();
    char m_d[8];
};
template void CHBList<E08734da8>::reserve(int n);

struct E088b8e94 {
    E088b8e94();
    char m_d[8];
};
template void CHBList<E088b8e94>::reserve(int n);

struct E089a6338 {
    E089a6338();
    char m_d[8];
};
template void CHBList<E089a6338>::reserve(int n);

struct E089a68d4 {
    E089a68d4();
    char m_d[8];
};
template void CHBList<E089a68d4>::reserve(int n);

struct E08d0c174 {
    E08d0c174();
    char m_d[16];
};
template void CHBList<E08d0c174>::reserve(int n);

struct E08d2192c {
    E08d2192c();
    char m_d[8];
};
template void CHBList<E08d2192c>::reserve(int n);
