/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E086df378D1Ev=0x086df378 _ZN7CHBListI9E086df378ED1Ev=0x08643568 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E086df378 {
    virtual ~E086df378();
    int m[19];
};

template CHBList<E086df378>::~CHBList();

