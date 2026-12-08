/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9E085449c4C1Ev=0x085432d4 _Z10hbListCopyI9E085449c4EvPT_PKS1_i=0x08543470 _ZN7CHBListI9E085449c4E7reserveEi=0x085449c4 _ZN9E085be6d8C1Ev=0x085bd1a8 _Z10hbListCopyI9E085be6d8EvPT_PKS1_i=0x085bd88c _ZN7CHBListI9E085be6d8E7reserveEi=0x085be6d8 _ZN9E085be818C1Ev=0x085bf414 _Z10hbListCopyI9E085be818EvPT_PKS1_i=0x085bd99c _ZN7CHBListI9E085be818E7reserveEi=0x085be818 _ZN9E085beaa4C1Ev=0x085c0080 _Z10hbListCopyI9E085beaa4EvPT_PKS1_i=0x085bdbb8 _ZN7CHBListI9E085beaa4E7reserveEi=0x085beaa4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E085449c4 {
    E085449c4();
    virtual ~E085449c4();
    int m[9];
};

template <> void hbListCopy<E085449c4>(E085449c4 *dst, const E085449c4 *src, int n);
template void CHBList<E085449c4>::reserve(int n);

struct E085be6d8 {
    E085be6d8();
    virtual ~E085be6d8();
    int m[4];
};

template <> void hbListCopy<E085be6d8>(E085be6d8 *dst, const E085be6d8 *src, int n);
template void CHBList<E085be6d8>::reserve(int n);

struct E085be818 {
    E085be818();
    virtual ~E085be818();
    int m[11];
};

template <> void hbListCopy<E085be818>(E085be818 *dst, const E085be818 *src, int n);
template void CHBList<E085be818>::reserve(int n);

struct E085beaa4 {
    E085beaa4();
    virtual ~E085beaa4();
    int m[5];
};

template <> void hbListCopy<E085beaa4>(E085beaa4 *dst, const E085beaa4 *src, int n);
template void CHBList<E085beaa4>::reserve(int n);

