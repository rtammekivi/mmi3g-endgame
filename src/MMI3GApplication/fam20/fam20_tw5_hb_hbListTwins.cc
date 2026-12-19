/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9E0806145cC1Ev=0x080604c8 _Z10hbListCopyI9E0806145cEvPT_PKS1_i=0x080613e0 _ZN7CHBListI9E0806145cE6insertEiiPKS0_=0x0806145c _ZN9E0806e270C1Ev=0x08073cdc _Z10hbListCopyI9E0806e270EvPT_PKS1_i=0x0806e1f4 _ZN7CHBListI9E0806e270E6insertEiiPKS0_=0x0806e270 _ZN9E08070830C1Ev=0x08070088 _Z10hbListCopyI9E08070830EvPT_PKS1_i=0x08070350 _ZN7CHBListI9E08070830E7reserveEi=0x08070830 _ZN9E08333b70C1Ev=0x0832b36c _Z10hbListCopyI9E08333b70EvPT_PKS1_i=0x08333b00 _ZN7CHBListI9E08333b70E7reserveEi=0x08333b70 _ZN9E0856adccC1Ev=0x0816ab80 _Z10hbListCopyI9E0856adccEvPT_PKS1_i=0x0816bbc4 _ZN7CHBListI9E0856adccE6insertEiiPKS0_=0x0856adcc _ZN9E08d2d9ccC1Ev=0x08d30d24 _Z10hbListCopyI9E08d2d9ccEvPT_PKS1_i=0x08d29bc4 _ZN7CHBListI9E08d2d9ccE7reserveEi=0x08d2d9cc */
#include "CHBList.h"

struct E0806145c {
    E0806145c();
    ~E0806145c() {}
    E0806145c &operator=(const E0806145c &e) __asm__("FUN_080613b4");
    char m_d[16];
};
template void CHBList<E0806145c>::insert(int index, int n, const E0806145c *values);


struct E0806e270 {
    E0806e270();
    ~E0806e270() {}
    E0806e270 &operator=(const E0806e270 &e) __asm__("FUN_08073d58");
    char m_d[8];
};
template void CHBList<E0806e270>::insert(int index, int n, const E0806e270 *values);


struct E08070830 {
    E08070830();
    ~E08070830() {}
    char m_d[12];
};
template void CHBList<E08070830>::reserve(int n);

struct E08333b70 {
    E08333b70();
    ~E08333b70() {}
    char m_d[12];
};
template void CHBList<E08333b70>::reserve(int n);

struct E0856adcc {
    E0856adcc();
    ~E0856adcc() {}
    E0856adcc &operator=(const E0856adcc &e) __asm__("FUN_08d31104");
    char m_d[32];
};
template void CHBList<E0856adcc>::insert(int index, int n, const E0856adcc *values);


struct E08d2d9cc {
    E08d2d9cc();
    ~E08d2d9cc() {}
    char m_d[24];
};
template void CHBList<E08d2d9cc>::reserve(int n);
