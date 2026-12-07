/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E08539384D1Ev=0x08539384 _ZN7CHBListI9E08539384ED1Ev=0x0852c198 _ZN9E08539c0cD1Ev=0x08539c0c _ZN7CHBListI9E08539c0cED1Ev=0x0852c1f0 _ZN9E09078d6cD1Ev=0x09078d6c _ZN7CHBListI9E09078d6cED1Ev=0x08905c74 _ZN9E089c1a38D1Ev=0x089c1a38 _ZN7CHBListI9E089c1a38ED1Ev=0x089bdf6c _ZN9E089c3cb8D1Ev=0x089c3cb8 _ZN7CHBListI9E089c3cb8ED1Ev=0x089c44bc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E08539384 {
    ~E08539384();
    int m[10];
};

template CHBList<E08539384>::~CHBList();

struct E08539c0c {
    ~E08539c0c();
    int m[14];
};

template CHBList<E08539c0c>::~CHBList();

struct E09078d6c {
    ~E09078d6c();
    int m[10];
};

template CHBList<E09078d6c>::~CHBList();

struct E089c1a38 {
    ~E089c1a38();
    int m[15];
};

template CHBList<E089c1a38>::~CHBList();

struct E089c3cb8 {
    ~E089c3cb8();
    int m[17];
};

template CHBList<E089c3cb8>::~CHBList();

