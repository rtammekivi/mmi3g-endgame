/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN9E0860ca4cD1Ev=0x08609ae0 _ZN7CHBListI9E0860ca4cED1Ev=0x0860ca4c _ZN9E0860cce4D1Ev=0x0860cca0 _ZN7CHBListI9E0860cce4ED1Ev=0x0860cce4 _ZN9E0860f5a0D1Ev=0x0860cea8 _ZN7CHBListI9E0860f5a0ED1Ev=0x0860f5a0 _ZN9E0860f718D1Ev=0x0860f6f0 _ZN7CHBListI9E0860f718ED1Ev=0x0860f718 _ZN9E08626f14D1Ev=0x08077774 _ZN7CHBListI9E08626f14ED1Ev=0x08626f14 _ZN9E08626fa0D1Ev=0x08626f6c _ZN7CHBListI9E08626fa0ED1Ev=0x08626fa0 _ZN9E0864b0b0D1Ev=0x0864acf8 _ZN7CHBListI9E0864b0b0ED1Ev=0x0864b0b0 _ZN9E0865c0e4D1Ev=0x0865bc94 _ZN7CHBListI9E0865c0e4ED1Ev=0x0865c0e4 _ZN9E0865c5b4D1Ev=0x0865c030 _ZN7CHBListI9E0865c5b4ED1Ev=0x0865c5b4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct E0860ca4c {
    ~E0860ca4c();
    int m[3];
};

template CHBList<E0860ca4c>::~CHBList();

struct E0860cce4 {
    ~E0860cce4();
    int m[9];
};

template CHBList<E0860cce4>::~CHBList();

struct E0860f5a0 {
    ~E0860f5a0();
    int m[5];
};

template CHBList<E0860f5a0>::~CHBList();

struct E0860f718 {
    ~E0860f718();
    int m[5];
};

template CHBList<E0860f718>::~CHBList();

struct E08626f14 {
    ~E08626f14();
    int m[6];
};

template CHBList<E08626f14>::~CHBList();

struct E08626fa0 {
    ~E08626fa0();
    int m[14];
};

template CHBList<E08626fa0>::~CHBList();

struct E0864b0b0 {
    ~E0864b0b0();
    int m[14];
};

template CHBList<E0864b0b0>::~CHBList();

struct E0865c0e4 {
    ~E0865c0e4();
    int m[6];
};

template CHBList<E0865c0e4>::~CHBList();

struct E0865c5b4 {
    ~E0865c5b4();
    int m[15];
};

template CHBList<E0865c5b4>::~CHBList();

