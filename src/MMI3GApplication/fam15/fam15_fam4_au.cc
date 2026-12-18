/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E08d35624D1Ev=0x0925a6fc _ZN7CHBListI9E08d35624ED1Ev=0x08d35624 _ZN9E08d36fa4D1Ev=0x0925a5a0 _ZN7CHBListI9E08d36fa4ED1Ev=0x08d36fa4 _ZN9E08e5c20cD1Ev=0x08e5ba18 _ZN7CHBListI9E08e5c20cED1Ev=0x08e5c20c _ZN9E08e668e8D1Ev=0x08e668c4 _ZN7CHBListI9E08e668e8ED1Ev=0x08e668e8 _ZN9E08e6be30D1Ev=0x08e66738 _ZN7CHBListI9E08e6be30ED1Ev=0x08e6be30 _ZN9E0925b4e4D1Ev=0x09263850 _ZN7CHBListI9E0925b4e4ED1Ev=0x0925b4e4 _ZN9E0925bb88D1Ev=0x092638bc _ZN7CHBListI9E0925bb88ED1Ev=0x0925bb88 _ZN9E09332da0D1Ev=0x0925a654 _ZN7CHBListI9E09332da0ED1Ev=0x09332da0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
struct E08d35624 {
    ~E08d35624();
    int m[1];
};

template CHBList<E08d35624>::~CHBList();

struct E08d36fa4 {
    ~E08d36fa4();
    int m[1];
};

template CHBList<E08d36fa4>::~CHBList();

struct E08e5c20c {
    ~E08e5c20c();
    int m[1];
};

template CHBList<E08e5c20c>::~CHBList();

struct E08e668e8 {
    ~E08e668e8();
    int m[1];
};

template CHBList<E08e668e8>::~CHBList();

struct E08e6be30 {
    ~E08e6be30();
    int m[1];
};

template CHBList<E08e6be30>::~CHBList();

struct E0925b4e4 {
    ~E0925b4e4();
    int m[1];
};

template CHBList<E0925b4e4>::~CHBList();

struct E0925bb88 {
    ~E0925bb88();
    int m[1];
};

template CHBList<E0925bb88>::~CHBList();

struct E09332da0 {
    ~E09332da0();
    int m[1];
};

template CHBList<E09332da0>::~CHBList();
