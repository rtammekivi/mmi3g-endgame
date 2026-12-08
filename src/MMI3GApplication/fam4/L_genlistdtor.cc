/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E086d03bcD1Ev=0x086d03bc _ZN7CHBListI9E086d03bcED1Ev=0x0869b0d8 _ZN9E0804d6fcD1Ev=0x0804d6fc _ZN7CHBListI9E0804d6fcED1Ev=0x086efcb8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E086d03bc {
    virtual ~E086d03bc();
    int m[14];
};

template CHBList<E086d03bc>::~CHBList();

struct E0804d6fc {
    virtual ~E0804d6fc();
    int m[9];
};

template CHBList<E0804d6fc>::~CHBList();

