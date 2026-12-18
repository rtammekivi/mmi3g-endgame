/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E0868db8cD1Ev=0x0868db58 _ZN7CHBListI9E0868db8cED1Ev=0x0868db8c _ZN9E0868f690D1Ev=0x0868f65c _ZN7CHBListI9E0868f690ED1Ev=0x0868f690 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0868db8c {
    ~E0868db8c();
    int m[1];
};

template CHBList<E0868db8c>::~CHBList();

struct E0868f690 {
    ~E0868f690();
    int m[1];
};

template CHBList<E0868f690>::~CHBList();
