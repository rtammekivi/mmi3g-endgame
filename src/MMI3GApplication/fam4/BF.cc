/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E0868a6d4D1Ev=0x0868a5d8 _ZN7CHBListI9E0868a6d4ED1Ev=0x0868a6d4 _ZN9E086a1400D1Ev=0x086a13d6 _ZN7CHBListI9E086a1400ED1Ev=0x086a1400 _ZN9E086bcd8cD1Ev=0x086bcd44 _ZN7CHBListI9E086bcd8cED1Ev=0x086bcd8c _ZN9E086c9c34D1Ev=0x08609ae0 _ZN7CHBListI9E086c9c34ED1Ev=0x086c9c34 _ZN9E086cc654D1Ev=0x086cc628 _ZN7CHBListI9E086cc654ED1Ev=0x086cc654 _ZN9E086ec4fcD1Ev=0x086ec494 _ZN7CHBListI9E086ec4fcED1Ev=0x086ec4fc _ZN9E086ef2c8D1Ev=0x086ef290 _ZN7CHBListI9E086ef2c8ED1Ev=0x086ef2c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E0868a6d4 {
    ~E0868a6d4();
    int m[2];
};

template CHBList<E0868a6d4>::~CHBList();

struct E086a1400 {
    ~E086a1400();
    int m[2];
};

template CHBList<E086a1400>::~CHBList();

struct E086bcd8c {
    ~E086bcd8c();
    int m[2];
};

template CHBList<E086bcd8c>::~CHBList();

struct E086c9c34 {
    ~E086c9c34();
    int m[8];
};

template CHBList<E086c9c34>::~CHBList();

struct E086cc654 {
    ~E086cc654();
    int m[2];
};

template CHBList<E086cc654>::~CHBList();

struct E086ec4fc {
    ~E086ec4fc();
    int m[4];
};

template CHBList<E086ec4fc>::~CHBList();

struct E086ef2c8 {
    ~E086ef2c8();
    int m[2];
};

template CHBList<E086ef2c8>::~CHBList();
