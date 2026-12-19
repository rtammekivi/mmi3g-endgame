/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9E08085b64C1Ev=0x080967a0 _Z10hbListCopyI9E08085b64EvPT_PKS1_i=0x08085ae8 _ZN7CHBListI9E08085b64E7reserveEi=0x08085b64 _ZN9E080ecec0C1Ev=0x080f41e4 _Z10hbListCopyI9E080ecec0EvPT_PKS1_i=0x080e1790 _ZN7CHBListI9E080ecec0E7reserveEi=0x080ecec0 _ZN9E08112564C1Ev=0x08d65c98 _Z10hbListCopyI9E08112564EvPT_PKS1_i=0x081124e8 _ZN7CHBListI9E08112564E7reserveEi=0x08112564 _ZN9E081150f8C1Ev=0x08338bac _Z10hbListCopyI9E081150f8EvPT_PKS1_i=0x0811507c _ZN7CHBListI9E081150f8E7reserveEi=0x081150f8 _ZN9E081632f0C1Ev=0x0815d93c _Z10hbListCopyI9E081632f0EvPT_PKS1_i=0x08163274 _ZN7CHBListI9E081632f0E7reserveEi=0x081632f0 _ZN9E0816bf78C1Ev=0x08d65fcc _Z10hbListCopyI9E0816bf78EvPT_PKS1_i=0x0816befc _ZN7CHBListI9E0816bf78E7reserveEi=0x0816bf78 _ZN9E081b352cC1Ev=0x08e4a318 _Z10hbListCopyI9E081b352cEvPT_PKS1_i=0x081b1cc4 _ZN7CHBListI9E081b352cE7reserveEi=0x081b352c _ZN9E081b366cC1Ev=0x08e49fb0 _Z10hbListCopyI9E081b366cEvPT_PKS1_i=0x081b2078 _ZN7CHBListI9E081b366cE7reserveEi=0x081b366c _ZN9E082121b4C1Ev=0x08e9f16c _Z10hbListCopyI9E082121b4EvPT_PKS1_i=0x08212138 _ZN7CHBListI9E082121b4E7reserveEi=0x082121b4 _ZN9E08337e04C1Ev=0x08336920 _Z10hbListCopyI9E08337e04EvPT_PKS1_i=0x081645a8 _ZN7CHBListI9E08337e04E7reserveEi=0x08337e04 _ZN9E083381e4C1Ev=0x08336d40 _Z10hbListCopyI9E083381e4EvPT_PKS1_i=0x08338168 _ZN7CHBListI9E083381e4E7reserveEi=0x083381e4 _ZN9E08410544C1Ev=0x08f7de78 _Z10hbListCopyI9E08410544EvPT_PKS1_i=0x084104c8 _ZN7CHBListI9E08410544E7reserveEi=0x08410544 _ZN9E08469368C1Ev=0x08467838 _Z10hbListCopyI9E08469368EvPT_PKS1_i=0x083d134c _ZN7CHBListI9E08469368E7reserveEi=0x08469368 _ZN9E08d2db00C1Ev=0x081b030c _Z10hbListCopyI9E08d2db00EvPT_PKS1_i=0x08d29d14 _ZN7CHBListI9E08d2db00E7reserveEi=0x08d2db00 _ZN9E08d62eb8C1Ev=0x080f8fd4 _Z10hbListCopyI9E08d62eb8EvPT_PKS1_i=0x08d62e58 _ZN7CHBListI9E08d62eb8E7reserveEi=0x08d62eb8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08085b64 {
    E08085b64();
    virtual ~E08085b64();
    int m[10];
};

template <> void hbListCopy<E08085b64>(E08085b64 *dst, const E08085b64 *src, int n);
template void CHBList<E08085b64>::reserve(int n);

struct E080ecec0 {
    E080ecec0();
    virtual ~E080ecec0();
    int m[13];
};

template <> void hbListCopy<E080ecec0>(E080ecec0 *dst, const E080ecec0 *src, int n);
template void CHBList<E080ecec0>::reserve(int n);

struct E08112564 {
    E08112564();
    virtual ~E08112564();
    int m[16];
};

template <> void hbListCopy<E08112564>(E08112564 *dst, const E08112564 *src, int n);
template void CHBList<E08112564>::reserve(int n);

struct E081150f8 {
    E081150f8();
    virtual ~E081150f8();
    int m[11];
};

template <> void hbListCopy<E081150f8>(E081150f8 *dst, const E081150f8 *src, int n);
template void CHBList<E081150f8>::reserve(int n);

struct E081632f0 {
    E081632f0();
    virtual ~E081632f0();
    int m[19];
};

template <> void hbListCopy<E081632f0>(E081632f0 *dst, const E081632f0 *src, int n);
template void CHBList<E081632f0>::reserve(int n);

struct E0816bf78 {
    E0816bf78();
    virtual ~E0816bf78();
    int m[10];
};

template <> void hbListCopy<E0816bf78>(E0816bf78 *dst, const E0816bf78 *src, int n);
template void CHBList<E0816bf78>::reserve(int n);

struct E081b352c {
    E081b352c();
    virtual ~E081b352c();
    int m[6];
};

template <> void hbListCopy<E081b352c>(E081b352c *dst, const E081b352c *src, int n);
template void CHBList<E081b352c>::reserve(int n);

struct E081b366c {
    E081b366c();
    virtual ~E081b366c();
    int m[11];
};

template <> void hbListCopy<E081b366c>(E081b366c *dst, const E081b366c *src, int n);
template void CHBList<E081b366c>::reserve(int n);

struct E082121b4 {
    E082121b4();
    virtual ~E082121b4();
    int m[2];
};

template <> void hbListCopy<E082121b4>(E082121b4 *dst, const E082121b4 *src, int n);
template void CHBList<E082121b4>::reserve(int n);

struct E08337e04 {
    E08337e04();
    virtual ~E08337e04();
    int m[2];
};

template <> void hbListCopy<E08337e04>(E08337e04 *dst, const E08337e04 *src, int n);
template void CHBList<E08337e04>::reserve(int n);

struct E083381e4 {
    E083381e4();
    virtual ~E083381e4();
    int m[6];
};

template <> void hbListCopy<E083381e4>(E083381e4 *dst, const E083381e4 *src, int n);
template void CHBList<E083381e4>::reserve(int n);

struct E08410544 {
    E08410544();
    virtual ~E08410544();
    int m[6];
};

template <> void hbListCopy<E08410544>(E08410544 *dst, const E08410544 *src, int n);
template void CHBList<E08410544>::reserve(int n);

struct E08469368 {
    E08469368();
    virtual ~E08469368();
    int m[4];
};

template <> void hbListCopy<E08469368>(E08469368 *dst, const E08469368 *src, int n);
template void CHBList<E08469368>::reserve(int n);

struct E08d2db00 {
    E08d2db00();
    virtual ~E08d2db00();
    int m[4];
};

template <> void hbListCopy<E08d2db00>(E08d2db00 *dst, const E08d2db00 *src, int n);
template void CHBList<E08d2db00>::reserve(int n);

struct E08d62eb8 {
    E08d62eb8();
    virtual ~E08d62eb8();
    int m[2];
};

template <> void hbListCopy<E08d62eb8>(E08d62eb8 *dst, const E08d62eb8 *src, int n);
template void CHBList<E08d62eb8>::reserve(int n);

