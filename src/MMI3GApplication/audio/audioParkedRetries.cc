/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

struct S8439c94 {
    short a;
    short b;
    S8439c94 &operator=(const S8439c94 &o) __asm__("FUN_08439c94");
};

S8439c94 &S8439c94::operator=(const S8439c94 &o)
{
    if (this != &o) {
        a = o.a;
        b = o.b;
    }
    return *this;
}

class CObj86027f4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(const CHBString &s);
};

int f0804b874(const void *p, const char *k, const char **out) __asm__("FUN_0804b874");
extern const char s_095a0144[] __asm__("s_095a0144");
extern const char s_095a017c[] __asm__("s_095a017c");
extern const char s_095a0184[] __asm__("s_095a0184");
extern const char s_095a01c8[] __asm__("s_095a01c8");

static inline int isNull2(const void *a, const void *b) { return a == 0 || b == 0; }

int f086027f4(void *self, const void *p, CObj86027f4 *obj) __asm__("FUN_086027f4");
int f086027f4(void *self, const void *p, CObj86027f4 *obj)
{
    register const char *z __asm__("r0") = 0;
    const char *val = z;
    CHBTrace trace((const CHBTraceInfo *)0x09ce2efc);
    if (isNull2(p, obj)) {
        trace.error(s_095a0144);
        return 0;
    }
    if (f0804b874(p, s_095a017c, &val) != 0)
        trace.error(s_095a0184);
    else if (!obj->v4(CHBString(val)))
        trace.error(s_095a01c8);
    return 1;
}
