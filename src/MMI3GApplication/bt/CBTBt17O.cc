/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11DescA084a02C1EPvii=0x084a029c */
#include "CHBString.h"

struct DescA084a02 {
    DescA084a02(void *owner, int a, int b);
    int m_0[4];
};

struct InitPair {
    int a;
    int b;
};

class ApiA084a02 {
public:
    void base() __asm__("FUN_08f72544");
    void add(const CHBString &name, const DescA084a02 &d) __asm__("FUN_08f72de4");
    void ctor();
};

extern char vT[] __asm__("d_0952c0e0");
extern const InitPair init0 __asm__("d_0952c3cc");
extern const InitPair init1 __asm__("d_0952c3e4");
extern const InitPair init2 __asm__("d_0952c404");
extern const char name0[] __asm__("s_0952c3d4");
extern const char name1[] __asm__("s_0952c3ec");
extern const char name2[] __asm__("s_0952c40c");

void FUN_084a02b8(ApiA084a02 *self) __asm__("FUN_084a02b8");
void FUN_084a02b8(ApiA084a02 *self)
{
    self->base();
    *(char **)self = vT;
    DescA084a02 d0(self, init0.a, init0.b);
    self->add(CHBString(name0), d0);
    DescA084a02 d1(self, init1.a, init1.b);
    self->add(CHBString(name1), d1);
    DescA084a02 d2(self, init2.a, init2.b);
    self->add(CHBString(name2), d2);
}
