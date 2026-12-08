/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9R08776d68D1Ev=0x087743ec _ZN9R08776d68D2Ev=0x087743ec _ZN7CHBListI9R08776d68ED1Ev=0x08776d68 _ZN9R0878372cD1Ev=0x087836f8 _ZN9R0878372cD2Ev=0x087836f8 _ZN7CHBListI9R0878372cED1Ev=0x0878372c _ZN9R0879ed68D1Ev=0x0879ea1c _ZN9R0879ed68D2Ev=0x0879ea1c _ZN7CHBListI9R0879ed68ED1Ev=0x0879ed68 _ZN9R087b5c44D1Ev=0x087b5a54 _ZN9R087b5c44D2Ev=0x087b5a54 _ZN7CHBListI9R087b5c44ED1Ev=0x087b5c44 _ZN9R087cb368D1Ev=0x087cb2c0 _ZN9R087cb368D2Ev=0x087cb2c0 _ZN7CHBListI9R087cb368ED1Ev=0x087cb368 _ZN9R087cff40D1Ev=0x087cff30 _ZN9R087cff40D2Ev=0x087cff30 _ZN7CHBListI9R087cff40ED1Ev=0x087cff40 */
#include "CHBList.h"

struct R08776d68 {
    char m_pad[28];
    ~R08776d68();
};

template CHBList<R08776d68>::~CHBList();

struct R0878372c {
    char m_pad[104];
    ~R0878372c();
};

template CHBList<R0878372c>::~CHBList();

struct R0879ed68 {
    char m_pad[48];
    ~R0879ed68();
};

template CHBList<R0879ed68>::~CHBList();

struct R087b5c44 {
    char m_pad[52];
    ~R087b5c44();
};

template CHBList<R087b5c44>::~CHBList();

struct R087cb368 {
    char m_pad[12];
    ~R087cb368();
};

template CHBList<R087cb368>::~CHBList();

struct R087cff40 {
    char m_pad[20];
    ~R087cff40();
};

template CHBList<R087cff40>::~CHBList();
