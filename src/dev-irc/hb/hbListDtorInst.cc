/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0806a4d4 _ZN9E0806bdf0D1Ev=0x0806bd86 _ZN7CHBListI9E0806bdf0ED1Ev=0x0806bdf0 _ZN9E0806be48D1Ev=0x0806bd94 _ZN7CHBListI9E0806be48ED1Ev=0x0806be48 _ZN9E0806bea0D1Ev=0x0806bd78 _ZN7CHBListI9E0806bea0ED1Ev=0x0806bea0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E0806bdf0 {
    ~E0806bdf0();
    int m[2];
};

template CHBList<E0806bdf0>::~CHBList();

struct E0806be48 {
    ~E0806be48();
    int m[2];
};

template CHBList<E0806be48>::~CHBList();

struct E0806bea0 {
    ~E0806bea0();
    int m[2];
};

template CHBList<E0806bea0>::~CHBList();
