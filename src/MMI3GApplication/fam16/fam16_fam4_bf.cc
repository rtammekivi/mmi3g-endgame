/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E088dd314D1Ev=0x088dd29a _ZN7CHBListI9E088dd314ED1Ev=0x088dd314 _ZN9E088deb6cD1Ev=0x088deb5e _ZN7CHBListI9E088deb6cED1Ev=0x088deb6c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E088dd314 {
    ~E088dd314();
    int m[2];
};

template CHBList<E088dd314>::~CHBList();

struct E088deb6c {
    ~E088deb6c();
    int m[2];
};

template CHBList<E088deb6c>::~CHBList();
