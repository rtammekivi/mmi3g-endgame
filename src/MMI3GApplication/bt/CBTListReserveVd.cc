/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9E084a5964C1Ev=0x084a22f8 _Z10hbListCopyI9E084a5964EvPT_PKS1_i=0x084a4538 _ZN7CHBListI9E084a5964E7reserveEi=0x084a5964 _ZN9E084a5ba0C1Ev=0x084a316c _Z10hbListCopyI9E084a5ba0EvPT_PKS1_i=0x084a5b24 _ZN7CHBListI9E084a5ba0E7reserveEi=0x084a5ba0 _ZN9E084a5fb0C1Ev=0x084a2f74 _Z10hbListCopyI9E084a5fb0EvPT_PKS1_i=0x084a5f34 _ZN7CHBListI9E084a5fb0E7reserveEi=0x084a5fb0 _ZN9E084b99d0C1Ev=0x084af774 _Z10hbListCopyI9E084b99d0EvPT_PKS1_i=0x084b5f68 _ZN7CHBListI9E084b99d0E7reserveEi=0x084b99d0 _ZN9E084b9e50C1Ev=0x084b3ce8 _Z10hbListCopyI9E084b9e50EvPT_PKS1_i=0x084b9dd4 _ZN7CHBListI9E084b9e50E7reserveEi=0x084b9e50 _ZN9E084ba260C1Ev=0x084b3ae8 _Z10hbListCopyI9E084ba260EvPT_PKS1_i=0x084ba1e4 _ZN7CHBListI9E084ba260E7reserveEi=0x084ba260 _ZN9E084ba670C1Ev=0x084b3938 _Z10hbListCopyI9E084ba670EvPT_PKS1_i=0x084ba5f4 _ZN7CHBListI9E084ba670E7reserveEi=0x084ba670 _ZN9E084baa80C1Ev=0x084b3788 _Z10hbListCopyI9E084baa80EvPT_PKS1_i=0x084baa04 _ZN7CHBListI9E084baa80E7reserveEi=0x084baa80 _ZN9E084bae90C1Ev=0x084b35d8 _Z10hbListCopyI9E084bae90EvPT_PKS1_i=0x084bae14 _ZN7CHBListI9E084bae90E7reserveEi=0x084bae90 _ZN9E084bb2a0C1Ev=0x084b3428 _Z10hbListCopyI9E084bb2a0EvPT_PKS1_i=0x084bb224 _ZN7CHBListI9E084bb2a0E7reserveEi=0x084bb2a0 _ZN9E084bb6b0C1Ev=0x084b3268 _Z10hbListCopyI9E084bb6b0EvPT_PKS1_i=0x084bb634 _ZN7CHBListI9E084bb6b0E7reserveEi=0x084bb6b0 _ZN9E084c157cC1Ev=0x084be2a4 _Z10hbListCopyI9E084c157cEvPT_PKS1_i=0x084c038c _ZN7CHBListI9E084c157cE7reserveEi=0x084c157c _ZN9E084c17b8C1Ev=0x084be008 _Z10hbListCopyI9E084c17b8EvPT_PKS1_i=0x084c173c _ZN7CHBListI9E084c17b8E7reserveEi=0x084c17b8 _ZN9E084c1bc8C1Ev=0x084beedc _Z10hbListCopyI9E084c1bc8EvPT_PKS1_i=0x084c1b4c _ZN7CHBListI9E084c1bc8E7reserveEi=0x084c1bc8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E084a5964 {
    E084a5964();
    virtual ~E084a5964();
    int m[2];
};

template <> void hbListCopy<E084a5964>(E084a5964 *dst, const E084a5964 *src, int n);
template void CHBList<E084a5964>::reserve(int n);

struct E084a5ba0 {
    E084a5ba0();
    virtual ~E084a5ba0();
    int m[2];
};

template <> void hbListCopy<E084a5ba0>(E084a5ba0 *dst, const E084a5ba0 *src, int n);
template void CHBList<E084a5ba0>::reserve(int n);

struct E084a5fb0 {
    E084a5fb0();
    virtual ~E084a5fb0();
    int m[2];
};

template <> void hbListCopy<E084a5fb0>(E084a5fb0 *dst, const E084a5fb0 *src, int n);
template void CHBList<E084a5fb0>::reserve(int n);

struct E084b99d0 {
    E084b99d0();
    virtual ~E084b99d0();
    int m[2];
};

template <> void hbListCopy<E084b99d0>(E084b99d0 *dst, const E084b99d0 *src, int n);
template void CHBList<E084b99d0>::reserve(int n);

struct E084b9e50 {
    E084b9e50();
    virtual ~E084b9e50();
    int m[2];
};

template <> void hbListCopy<E084b9e50>(E084b9e50 *dst, const E084b9e50 *src, int n);
template void CHBList<E084b9e50>::reserve(int n);

struct E084ba260 {
    E084ba260();
    virtual ~E084ba260();
    int m[2];
};

template <> void hbListCopy<E084ba260>(E084ba260 *dst, const E084ba260 *src, int n);
template void CHBList<E084ba260>::reserve(int n);

struct E084ba670 {
    E084ba670();
    virtual ~E084ba670();
    int m[2];
};

template <> void hbListCopy<E084ba670>(E084ba670 *dst, const E084ba670 *src, int n);
template void CHBList<E084ba670>::reserve(int n);

struct E084baa80 {
    E084baa80();
    virtual ~E084baa80();
    int m[2];
};

template <> void hbListCopy<E084baa80>(E084baa80 *dst, const E084baa80 *src, int n);
template void CHBList<E084baa80>::reserve(int n);

struct E084bae90 {
    E084bae90();
    virtual ~E084bae90();
    int m[2];
};

template <> void hbListCopy<E084bae90>(E084bae90 *dst, const E084bae90 *src, int n);
template void CHBList<E084bae90>::reserve(int n);

struct E084bb2a0 {
    E084bb2a0();
    virtual ~E084bb2a0();
    int m[2];
};

template <> void hbListCopy<E084bb2a0>(E084bb2a0 *dst, const E084bb2a0 *src, int n);
template void CHBList<E084bb2a0>::reserve(int n);

struct E084bb6b0 {
    E084bb6b0();
    virtual ~E084bb6b0();
    int m[2];
};

template <> void hbListCopy<E084bb6b0>(E084bb6b0 *dst, const E084bb6b0 *src, int n);
template void CHBList<E084bb6b0>::reserve(int n);

struct E084c157c {
    E084c157c();
    virtual ~E084c157c();
    int m[2];
};

template <> void hbListCopy<E084c157c>(E084c157c *dst, const E084c157c *src, int n);
template void CHBList<E084c157c>::reserve(int n);

struct E084c17b8 {
    E084c17b8();
    virtual ~E084c17b8();
    int m[2];
};

template <> void hbListCopy<E084c17b8>(E084c17b8 *dst, const E084c17b8 *src, int n);
template void CHBList<E084c17b8>::reserve(int n);

struct E084c1bc8 {
    E084c1bc8();
    virtual ~E084c1bc8();
    int m[2];
};

template <> void hbListCopy<E084c1bc8>(E084c1bc8 *dst, const E084c1bc8 *src, int n);
template void CHBList<E084c1bc8>::reserve(int n);

