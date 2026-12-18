/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R08067a68C1Ev=0x080670b0 _ZN9R08067a68D1Ev=0x08065aec _Z10hbListCopyI9R08067a68EvPT_PKS1_i=0x080679f0 _ZN7CHBListI9R08067a68E7reserveEi=0x08067a68 _Z10hbListCopyI9R08077440EvPT_PKS1_i=0x0805ed48 _ZN7CHBListI9R08077440E7reserveEi=0x08077440 _ZN9R0808b6f8C1Ev=0x0808b18c _ZN9R0808b6f8D1Ev=0x0808b128 _Z10hbListCopyI9R0808b6f8EvPT_PKS1_i=0x0808b680 _ZN7CHBListI9R0808b6f8E7reserveEi=0x0808b6f8 _ZN9R0811ed10C1Ev=0x08d67868 _ZN9R0811ed10D1Ev=0x0811233c _Z10hbListCopyI9R0811ed10EvPT_PKS1_i=0x0811d988 _ZN7CHBListI9R0811ed10E7reserveEi=0x0811ed10 _ZN9R0848b5c8C1Ev=0x08f6d364 _ZN9R0848b5c8D1Ev=0x08f6d3a6 _Z10hbListCopyI9R0848b5c8EvPT_PKS1_i=0x084805fc _ZN7CHBListI9R0848b5c8E7reserveEi=0x0848b5c8 _Z10hbListCopyI9R089bc7b4EvPT_PKS1_i=0x089bc4d8 _ZN7CHBListI9R089bc7b4E7reserveEi=0x089bc7b4 _Z10hbListCopyI9R08e664dcEvPT_PKS1_i=0x08e6648c _ZN7CHBListI9R08e664dcE7reserveEi=0x08e664dc _ZN9R0925f1e0C1Ev=0x09263828 _ZN9R0925f1e0D1Ev=0x09263850 _Z10hbListCopyI9R0925f1e0EvPT_PKS1_i=0x0925ef18 _ZN7CHBListI9R0925f1e0E7reserveEi=0x0925f1e0 _ZN9R0925fa00C1Ev=0x09263894 _ZN9R0925fa00D1Ev=0x092638bc _Z10hbListCopyI9R0925fa00EvPT_PKS1_i=0x0925f988 _ZN7CHBListI9R0925fa00E7reserveEi=0x0925fa00 _ZN9R09260410C1Ev=0x0925a6d4 _ZN9R09260410D1Ev=0x0925a6fc _Z10hbListCopyI9R09260410EvPT_PKS1_i=0x09260148 _ZN7CHBListI9R09260410E7reserveEi=0x09260410 _ZN9R09260c30C1Ev=0x0925a578 _ZN9R09260c30D1Ev=0x0925a5a0 _Z10hbListCopyI9R09260c30EvPT_PKS1_i=0x09260bb8 _ZN7CHBListI9R09260c30E7reserveEi=0x09260c30 _ZN9R08438714C1Ev=0x08436d80 _Z10hbListCopyI9R08438714EvPT_PKS1_i=0x08437e80 _ZN7CHBListI9R08438714E7reserveEi=0x08438714 */
#include "CHBList.h"

struct R08067a68 {
    R08067a68();
    ~R08067a68();
    char m_d[4];
};
template void CHBList<R08067a68>::reserve(int n);

struct R08077440 { char m_d[4]; };
template void CHBList<R08077440>::reserve(int n);

struct R0808b6f8 {
    R0808b6f8();
    ~R0808b6f8();
    char m_d[4];
};
template void CHBList<R0808b6f8>::reserve(int n);

struct R0811ed10 {
    R0811ed10();
    ~R0811ed10();
    char m_d[168];
};
template void CHBList<R0811ed10>::reserve(int n);

struct R0848b5c8 {
    R0848b5c8();
    ~R0848b5c8();
    char m_d[4];
};
template void CHBList<R0848b5c8>::reserve(int n);

struct R089bc7b4 { char m_d[4]; };
template void CHBList<R089bc7b4>::reserve(int n);

struct R08e664dc { char m_d[4]; };
template void CHBList<R08e664dc>::reserve(int n);

struct R0925f1e0 {
    R0925f1e0();
    ~R0925f1e0();
    char m_d[4];
};
template void CHBList<R0925f1e0>::reserve(int n);

struct R0925fa00 {
    R0925fa00();
    ~R0925fa00();
    char m_d[4];
};
template void CHBList<R0925fa00>::reserve(int n);

struct R09260410 {
    R09260410();
    ~R09260410();
    char m_d[4];
};
template void CHBList<R09260410>::reserve(int n);

struct R09260c30 {
    R09260c30();
    ~R09260c30();
    char m_d[4];
};
template void CHBList<R09260c30>::reserve(int n);

struct R08438714 {
    R08438714();
    char m_d[4];
};
template void CHBList<R08438714>::reserve(int n);
