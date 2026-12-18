/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E0832761cD1Ev=0x083275a2 _ZN7CHBListI9E0832761cED1Ev=0x0832761c _ZN9E083c6840D1Ev=0x083c67f8 _ZN7CHBListI9E083c6840ED1Ev=0x083c6840 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0832761c {
    ~E0832761c();
    int m[1];
};

template CHBList<E0832761c>::~CHBList();

struct E083c6840 {
    ~E083c6840();
    int m[1];
};

template CHBList<E083c6840>::~CHBList();
