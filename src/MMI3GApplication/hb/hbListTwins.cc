/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9E08f6daccC1Ev=0x08f6d184 _Z10hbListCopyI9E08f6daccEvPT_PKS1_i=0x08f6d948 _ZN7CHBListI9E08f6daccE7reserveEi=0x08f6dacc _ZN9E093007a8C1Ev=0x093523f0 _Z10hbListCopyI9E093007a8EvPT_PKS1_i=0x092fff9c _ZN7CHBListI9E093007a8E7reserveEi=0x093007a8 _ZN9E08e60e50C1Ev=0x08e60870 _Z10hbListCopyI9E08e60e50EvPT_PKS1_i=0x08e60df0 _ZN7CHBListI9E08e60e50E6insertEiiPKS0_=0x08e60e50 _ZN9E09325ae4C1Ev=0x080bbd60 _Z10hbListCopyI9E09325ae4EvPT_PKS1_i=0x09325a68 _ZN7CHBListI9E09325ae4E6insertEiiPKS0_=0x09325ae4 */
#include "CHBList.h"

struct E08f6dacc {
    E08f6dacc();
    ~E08f6dacc() {}
    char m_d[12];
};
template void CHBList<E08f6dacc>::reserve(int n);

struct E093007a8 {
    E093007a8();
    ~E093007a8() {}
    char m_d[12];
};
template void CHBList<E093007a8>::reserve(int n);

struct E08e60e50 {
    E08e60e50();
    int m_d[2];
};
template void CHBList<E08e60e50>::insert(int index, int n, const E08e60e50 *values);

struct E09325ae4 {
    E09325ae4();
    ~E09325ae4() {}
    E09325ae4 &operator=(const E09325ae4 &e) __asm__("FUN_080bbd40");
    char m_d[16];
};
template void CHBList<E09325ae4>::insert(int index, int n, const E09325ae4 *values);
