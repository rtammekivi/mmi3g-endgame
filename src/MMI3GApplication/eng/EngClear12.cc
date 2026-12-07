/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9E08916ca0C1Ev=0x09078d98 _ZN9E08916ca0D1Ev=0x09078d6c _ZN7CHBListI9E08916ca0E6resizeEiRKS0_=0x08916ca0 _ZN9E08928690C1Ev=0x089280f8 _ZN9E08928690D1Ev=0x08928110 _ZN7CHBListI9E08928690E6resizeEiRKS0_=0x08928690 */
#include "CHBList.h"

struct E08916ca0 {
    E08916ca0();
    ~E08916ca0();
    char m_d[40];
};
template <> void CHBList<E08916ca0>::resize(int n, const E08916ca0 &fill);

struct C08916d20 {
    CHBList<E08916ca0> m_l;
    void f() __asm__("FUN_08916d20");
};

void C08916d20::f()
{
    E08916ca0 e;
    m_l.resize(0, e);
}

struct E08928690 {
    E08928690();
    ~E08928690();
    char m_d[32];
};
template <> void CHBList<E08928690>::resize(int n, const E08928690 &fill);

struct C08928714 {
    CHBList<E08928690> m_l;
    void f() __asm__("FUN_08928714");
};

void C08928714::f()
{
    E08928690 e;
    m_l.resize(0, e);
}
