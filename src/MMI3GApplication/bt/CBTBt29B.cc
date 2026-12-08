/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E08839524D1Ev=0x088394fc _ZN7CHBListI9E08839524ED1Ev=0x08839524 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08839524 {
    ~E08839524();
    int m[3];
};

template CHBList<E08839524>::~CHBList();

