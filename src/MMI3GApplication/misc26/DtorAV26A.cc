/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9C0843528cD1Ev=0x0843528c _ZN9A0843528cD1Ev=0x08433600 _ZN9B0843528cD1Ev=0x0808588c */
#include "CHBTrace.h"

struct A0843528c {
    ~A0843528c() __asm__("FUN_08433600");
    int count;
    int d[4];
};
struct B0843528c {
    ~B0843528c() __asm__("FUN_0808588c");
    int d[3];
};
extern const CHBTraceInfo ti0843528c __asm__("d_09cdbf9c");
int *at0843528c(A0843528c *, int) __asm__("FUN_08433a58");
void fr0843528c(int) __asm__("FUN_0847ba88");
void cl0843528c(A0843528c *) __asm__("FUN_08435250");
void rs0843528c(B0843528c *, int, unsigned char *) __asm__("FUN_08066840");

class C0843528c {
public:
    ~C0843528c();
    int m_0;
    int m_4;
    A0843528c m_8;
    B0843528c m_28;
};

C0843528c::~C0843528c()
{
    CHBTrace t(&ti0843528c);
    int i = 0;
    while (i < m_8.count) {
        if (at0843528c(&m_8, i)[1])
            fr0843528c(at0843528c(&m_8, i)[1]);
        i++;
    }
    cl0843528c(&m_8);
    unsigned char z = 0;
    rs0843528c(&m_28, 0, &z);
    m_0 = 0;
}
