/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN5E3da0D1Ev=0x087b3748 _ZN7CHBListI5E3da0ED2Ev=0x087b3da0 _ZN5E4908D1Ev=0x085d435c _ZN7CHBListI5E4908ED2Ev=0x085d4908 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI5E4978ED2Ev=0x085d4978 _ZN5E58f8D1Ev=0x085d4960 _ZN7CHBListI5E58f8ED2Ev=0x085d58f8 _ZN5E4898D1Ev=0x08077774 _ZN7CHBListI5E4898ED2Ev=0x085d4898 _ZN5E5950D1Ev=0x085d48f0 _ZN7CHBListI5E5950ED2Ev=0x085d5950 */
#include "CHBList.h"
#include "CHBString.h"

struct E4908 {
    ~E4908();
    char m_d[44];
};

template CHBList<E4908>::~CHBList();

struct E4978 {
    int m_a;
    int m_b;
    int m_c;
    CHBString m_s;
    int m_d;
};

template CHBList<E4978>::~CHBList();

struct E58f8 {
    ~E58f8();
    char m_d[60];
};

template CHBList<E58f8>::~CHBList();

struct E4898 {
    ~E4898();
    char m_d[12];
};

template CHBList<E4898>::~CHBList();

struct E5950 {
    ~E5950();
    char m_d[28];
};

template CHBList<E5950>::~CHBList();

struct E3da0 {
    ~E3da0();
    char m_d[20];
};

template CHBList<E3da0>::~CHBList();
