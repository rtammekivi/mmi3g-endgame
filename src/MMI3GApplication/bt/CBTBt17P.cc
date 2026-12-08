/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9D08497b90C1EPvii=0x08497b74 _ZN9D084a24b4C1EPvii=0x084a2498 _ZN9D084be544C1EPvii=0x084be528 */
#include "CHBString.h"

struct InitPair {
    int a;
    int b;
};

struct D08497b90 {
    D08497b90(void *owner, int a, int b);
    int m_0[4];
};

class A08497b90 {
public:
    void base() __asm__("FUN_08f72544");
    int add(const CHBString &name, const D08497b90 &d) __asm__("FUN_08f72de4");
};

extern char vt08497b90[] __asm__("s_09524854");
extern const InitPair init08497b90_0 __asm__("s_095260d4");
extern const char name08497b90_0[] __asm__("s_095260dc");

void FUN_08497b90(A08497b90 *self) __asm__("FUN_08497b90");
void FUN_08497b90(A08497b90 *self)
{
    self->base();
    *(char **)self = vt08497b90;
    D08497b90 d0(self, init08497b90_0.a, init08497b90_0.b);
    self->add(CHBString(name08497b90_0), d0);
}

struct D084a24b4 {
    D084a24b4(void *owner, int a, int b);
    int m_0[4];
};

class A084a24b4 {
public:
    void base() __asm__("FUN_08f72544");
    void add(const CHBString &name, const D084a24b4 &d) __asm__("FUN_08f72de4");
};

extern char vt084a24b4[] __asm__("s_0952ca60");
extern const InitPair init084a24b4_0 __asm__("s_0952d08c");
extern const char name084a24b4_0[] __asm__("s_0952d094");
extern const InitPair init084a24b4_1 __asm__("s_0952d0a8");
extern const char name084a24b4_1[] __asm__("s_0952d0b0");
extern const InitPair init084a24b4_2 __asm__("s_0952d0c0");
extern const char name084a24b4_2[] __asm__("s_0952d0c8");

void FUN_084a24b4(A084a24b4 *self) __asm__("FUN_084a24b4");
void FUN_084a24b4(A084a24b4 *self)
{
    self->base();
    *(char **)self = vt084a24b4;
    D084a24b4 d0(self, init084a24b4_0.a, init084a24b4_0.b);
    self->add(CHBString(name084a24b4_0), d0);
    D084a24b4 d1(self, init084a24b4_1.a, init084a24b4_1.b);
    self->add(CHBString(name084a24b4_1), d1);
    D084a24b4 d2(self, init084a24b4_2.a, init084a24b4_2.b);
    self->add(CHBString(name084a24b4_2), d2);
}

struct D084be544 {
    D084be544(void *owner, int a, int b);
    int m_0[4];
};

class A084be544 {
public:
    void base() __asm__("FUN_08f72544");
    void add(const CHBString &name, const D084be544 &d) __asm__("FUN_08f72de4");
};

extern char vt084be544[] __asm__("s_095384ec");
extern const InitPair init084be544_0 __asm__("s_09538ba8");
extern const char name084be544_0[] __asm__("s_09538bb0");
extern const InitPair init084be544_1 __asm__("s_09538bc0");
extern const char name084be544_1[] __asm__("s_09538bc8");
extern const InitPair init084be544_2 __asm__("s_09538be0");
extern const char name084be544_2[] __asm__("s_09538be8");
extern const InitPair init084be544_3 __asm__("s_09538c04");
extern const char name084be544_3[] __asm__("s_09538c0c");

void FUN_084be544(A084be544 *self) __asm__("FUN_084be544");
void FUN_084be544(A084be544 *self)
{
    self->base();
    *(char **)self = vt084be544;
    D084be544 d0(self, init084be544_0.a, init084be544_0.b);
    self->add(CHBString(name084be544_0), d0);
    D084be544 d1(self, init084be544_1.a, init084be544_1.b);
    self->add(CHBString(name084be544_1), d1);
    D084be544 d2(self, init084be544_2.a, init084be544_2.b);
    self->add(CHBString(name084be544_2), d2);
    D084be544 d3(self, init084be544_3.a, init084be544_3.b);
    self->add(CHBString(name084be544_3), d3);
}

