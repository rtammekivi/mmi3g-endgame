/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBString.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info[] __asm__("d_09ce3c30");

int c0867706c(const char *) __asm__("FUN_086b36f0");
int f0867706c(char *self) __asm__("FUN_0867706c");
int f0867706c(char *self)
{
    G g(info);
    if (!*(int *)(self + 0x2bc))
        *(int *)(self + 0x2bc) = c0867706c(info);
    return *(int *)(self + 0x2bc);
}

int f0861c9d8(char *a, char *b) __asm__("FUN_0861c9d8");
int f0861c9d8(char *a, char *b)
{
    int r = 0;
    if (*(int *)a == *(int *)b && a[4] == b[4] && *(CHBString *)(a + 8) == *(CHBString *)(b + 8))
        r = 1;
    return r;
}

struct X5 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int v5();
};
struct V11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int);
};
X5 *g086770bc(char *) __asm__("FUN_0867706c");
void f086770bc(char *self) __asm__("FUN_086770bc");
void f086770bc(char *self)
{
    V11 *o = *(V11 **)(self + 0x134);
    if (o) {
        *(int *)(self + 0x40c) = 1;
        o->v11(g086770bc(self)->v5());
    }
}
