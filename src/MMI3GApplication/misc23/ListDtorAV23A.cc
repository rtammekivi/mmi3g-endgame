/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E08433600D1Ev=0x08077774 _ZN7CHBListI9E08433600ED1Ev=0x08433600 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08433600 {
    ~E08433600();
    int m[2];
};

template CHBList<E08433600>::~CHBList();
