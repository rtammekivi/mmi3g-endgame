/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9D084b0584C1EPvii=0x084b0568 */
#include "CHBString.h"

struct InitPair {
    int a;
    int b;
};

struct D084b0584 {
    D084b0584(void *owner, int a, int b);
    int m_0[4];
};

class A084b0584 {
public:
    void base() __asm__("FUN_08f72544");
    void add(const CHBString &name, const D084b0584 &d) __asm__("FUN_08f72de4");
};

extern char vt084b0584[] __asm__("s_09530938");
extern const InitPair init084b0584_0 __asm__("s_0953337c");
extern const char name084b0584_0[] __asm__("s_09533384");
extern const InitPair init084b0584_1 __asm__("s_0953339c");
extern const char name084b0584_1[] __asm__("s_095333a4");
extern const InitPair init084b0584_2 __asm__("s_095333c0");
extern const char name084b0584_2[] __asm__("s_095333c8");
extern const InitPair init084b0584_3 __asm__("s_095333dc");
extern const char name084b0584_3[] __asm__("s_095333e4");
extern const InitPair init084b0584_4 __asm__("s_09533400");
extern const char name084b0584_4[] __asm__("s_09533408");
extern const InitPair init084b0584_5 __asm__("s_09533420");
extern const char name084b0584_5[] __asm__("s_09533428");
extern const InitPair init084b0584_6 __asm__("s_0953343c");
extern const char name084b0584_6[] __asm__("s_09533444");
extern const InitPair init084b0584_7 __asm__("s_09533460");
extern const char name084b0584_7[] __asm__("s_09533468");
extern const InitPair init084b0584_8 __asm__("s_09533484");
extern const char name084b0584_8[] __asm__("s_0953348c");
extern const InitPair init084b0584_9 __asm__("s_095334a4");
extern const char name084b0584_9[] __asm__("s_095334ac");
extern const InitPair init084b0584_10 __asm__("s_095334bc");
extern const char name084b0584_10[] __asm__("s_095334c4");
extern const InitPair init084b0584_11 __asm__("s_095334dc");
extern const char name084b0584_11[] __asm__("s_095334e4");
extern const InitPair init084b0584_12 __asm__("s_095334fc");
extern const char name084b0584_12[] __asm__("s_09533504");
extern const InitPair init084b0584_13 __asm__("s_09533514");
extern const char name084b0584_13[] __asm__("s_0953351c");
extern const InitPair init084b0584_14 __asm__("s_0953352c");
extern const char name084b0584_14[] __asm__("s_09533534");
extern const InitPair init084b0584_15 __asm__("s_09533544");
extern const char name084b0584_15[] __asm__("s_0953354c");
extern const InitPair init084b0584_16 __asm__("s_0953355c");
extern const char name084b0584_16[] __asm__("s_09533564");
extern const InitPair init084b0584_17 __asm__("s_0953357c");
extern const char name084b0584_17[] __asm__("s_09533584");
extern const InitPair init084b0584_18 __asm__("s_09533594");
extern const char name084b0584_18[] __asm__("s_0953359c");
extern const InitPair init084b0584_19 __asm__("s_095335b4");
extern const char name084b0584_19[] __asm__("s_095335bc");
extern const InitPair init084b0584_20 __asm__("s_095335d0");
extern const char name084b0584_20[] __asm__("s_095335d8");
extern const InitPair init084b0584_21 __asm__("s_095335e8");
extern const char name084b0584_21[] __asm__("s_095335f0");
extern const InitPair init084b0584_22 __asm__("s_09533608");
extern const char name084b0584_22[] __asm__("s_09533610");

void FUN_084b0584(A084b0584 *self) __asm__("FUN_084b0584");
void FUN_084b0584(A084b0584 *self)
{
    self->base();
    *(char **)self = vt084b0584;
    D084b0584 d0(self, init084b0584_0.a, init084b0584_0.b);
    self->add(CHBString(name084b0584_0), d0);
    D084b0584 d1(self, init084b0584_1.a, init084b0584_1.b);
    self->add(CHBString(name084b0584_1), d1);
    D084b0584 d2(self, init084b0584_2.a, init084b0584_2.b);
    self->add(CHBString(name084b0584_2), d2);
    D084b0584 d3(self, init084b0584_3.a, init084b0584_3.b);
    self->add(CHBString(name084b0584_3), d3);
    D084b0584 d4(self, init084b0584_4.a, init084b0584_4.b);
    self->add(CHBString(name084b0584_4), d4);
    D084b0584 d5(self, init084b0584_5.a, init084b0584_5.b);
    self->add(CHBString(name084b0584_5), d5);
    D084b0584 d6(self, init084b0584_6.a, init084b0584_6.b);
    self->add(CHBString(name084b0584_6), d6);
    D084b0584 d7(self, init084b0584_7.a, init084b0584_7.b);
    self->add(CHBString(name084b0584_7), d7);
    D084b0584 d8(self, init084b0584_8.a, init084b0584_8.b);
    self->add(CHBString(name084b0584_8), d8);
    D084b0584 d9(self, init084b0584_9.a, init084b0584_9.b);
    self->add(CHBString(name084b0584_9), d9);
    D084b0584 d10(self, init084b0584_10.a, init084b0584_10.b);
    self->add(CHBString(name084b0584_10), d10);
    D084b0584 d11(self, init084b0584_11.a, init084b0584_11.b);
    self->add(CHBString(name084b0584_11), d11);
    D084b0584 d12(self, init084b0584_12.a, init084b0584_12.b);
    self->add(CHBString(name084b0584_12), d12);
    D084b0584 d13(self, init084b0584_13.a, init084b0584_13.b);
    self->add(CHBString(name084b0584_13), d13);
    D084b0584 d14(self, init084b0584_14.a, init084b0584_14.b);
    self->add(CHBString(name084b0584_14), d14);
    D084b0584 d15(self, init084b0584_15.a, init084b0584_15.b);
    self->add(CHBString(name084b0584_15), d15);
    D084b0584 d16(self, init084b0584_16.a, init084b0584_16.b);
    self->add(CHBString(name084b0584_16), d16);
    D084b0584 d17(self, init084b0584_17.a, init084b0584_17.b);
    self->add(CHBString(name084b0584_17), d17);
    D084b0584 d18(self, init084b0584_18.a, init084b0584_18.b);
    self->add(CHBString(name084b0584_18), d18);
    D084b0584 d19(self, init084b0584_19.a, init084b0584_19.b);
    self->add(CHBString(name084b0584_19), d19);
    D084b0584 d20(self, init084b0584_20.a, init084b0584_20.b);
    self->add(CHBString(name084b0584_20), d20);
    D084b0584 d21(self, init084b0584_21.a, init084b0584_21.b);
    self->add(CHBString(name084b0584_21), d21);
    D084b0584 d22(self, init084b0584_22.a, init084b0584_22.b);
    self->add(CHBString(name084b0584_22), d22);
}

