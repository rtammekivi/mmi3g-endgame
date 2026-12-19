/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E08062bc0D1Ev=0x08063002 _ZN7CHBListI9E08062bc0ED1Ev=0x08062bc0 _ZN9E08063688D1Ev=0x08065a22 _ZN7CHBListI9E08063688ED1Ev=0x08063688 _ZN9E0808b138D1Ev=0x0808b128 _ZN7CHBListI9E0808b138ED1Ev=0x0808b138 _ZN9E0844b78cD1Ev=0x08077774 _ZN7CHBListI9E0844b78cED1Ev=0x0844b78c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08062bc0 {
    ~E08062bc0();
    int m[1];
};

template CHBList<E08062bc0>::~CHBList();

struct E08063688 {
    ~E08063688();
    int m[1];
};

template CHBList<E08063688>::~CHBList();

struct E0808b138 {
    ~E0808b138();
    int m[1];
};

template CHBList<E0808b138>::~CHBList();

struct E0844b78c {
    ~E0844b78c();
    int m[1];
};

template CHBList<E0844b78c>::~CHBList();
