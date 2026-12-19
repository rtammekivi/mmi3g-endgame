/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
extern "C" void *memcpy(void *, const void *, unsigned);
#include "CHBString.h"
struct Q {
    const char *name;
    int kind;
    const char *value;
    int ptr;
};
int parse(void *msg, Q *q, int n) __asm__("FUN_09229828");
extern const Q t8624 __asm__("d_099e8624");
extern const Q t82f8 __asm__("d_099e82f8");
extern const Q t8604[2] __asm__("d_099e8604");
class R {
public:
    virtual void v0();
};
extern const Q t865c[3] __asm__("d_099e865c");
extern const Q t86cc[3] __asm__("d_099e86cc");
extern const Q t863c[2] __asm__("d_099e863c");
extern const Q t868c[4] __asm__("d_099e868c");
extern const char tb88c4[] __asm__("d_099e88c4");
extern const char tb88dc[] __asm__("d_099e88dc");
int lookup(const char *v, int n, const char *tbl, int m, int *out) __asm__("FUN_0922951c");
int f0922af6c(char *self, int b, int c, void *d) __asm__("FUN_0922af6c");
int f0922af6c(char *self, int b, int c, void *d)
{
    Q q;
    memcpy(&q, &t8624, sizeof q);
    if (!parse(d, &q, 1))
        b = 1;
    CHBString s(q.value);
    return (*(int (**)(char *, int, CHBString &, int))(*(char **)self + 64 + 48))(self, b, s, c);
}
int f09229e14(char *self, int b, int c, void *d) __asm__("FUN_09229e14");
int f09229e14(char *self, int b, int c, void *d)
{
    Q q;
    memcpy(&q, &t82f8, sizeof q);
    if (!b && !parse(d, &q, 1))
        b = 1;
    CHBString s(q.value);
    return (*(int (**)(char *, int, CHBString &, int))(*(char **)self + 20))(self, b, s, c);
}
int f0922aed4(char *self, int b, int c, void *d) __asm__("FUN_0922aed4");
int f0922aed4(char *self, int b, int c, void *d)
{
    Q q[2];
    memcpy(q, t8604, sizeof q);
    if (!parse(d, q, 2))
        b = 1;
    CHBString s(q[0].value);
    CHBString s2(q[1].value);
    return (*(int (**)(char *, int, CHBString &, CHBString &, int))(*(char **)self + 64 + 32))(self, b, s, s2, c);
}
int f0922b0b0(char *self, int b, int c, void *d) __asm__("FUN_0922b0b0");
int f0922b0b0(char *self, int b, int c, void *d)
{
    Q q[3];
    memcpy(q, t865c, sizeof q);
    if (!parse(d, q, 3))
        b = 1;
    CHBString s(q[0].value);
    CHBString s2(q[1].value);
    CHBString s3(q[2].value);
    return (*(int (**)(char *, int, CHBString &, CHBString &, CHBString &, int))(*(char **)self + 64 + 24))(self, b, s, s2, s3, c);
}
int f0922b248(char *self, int b, int c, void *d, int e) __asm__("FUN_0922b248");
int f0922b248(char *self, int b, int c, void *d, int e)
{
    Q q[3];
    memcpy(q, t86cc, sizeof q);
    if (!parse(d, q, 3))
        b = 1;
    CHBString s(q[0].value);
    CHBString s2(q[1].value);
    CHBString s3(q[2].value);
    return (*(int (**)(char *, int, CHBString &, CHBString &, CHBString &, int, int))(*(char **)self + 64 + 44))(self, b, s, s2, s3, e, c);
}
int f0922afec(char *self, int b, int c, void *d) __asm__("FUN_0922afec");
int f0922afec(char *self, int b, int c, void *d)
{
    Q q[2];
    memcpy(q, t863c, sizeof q);
    CHBString s;
    int n = 2;
    int out;
    if (!parse(d, q, 2))
        b = 1;
    else {
        n = lookup(q[1].value, 2, tb88c4, 3, &out);
        if (!out)
            b = 1;
        else
            s = q[0].value;
    }
    return (*(int (**)(char *, int, CHBString &, int, int))(*(char **)self + 64 + 52))(self, b, s, n, c);
}
int f0922b15c(char *self, int b, int c, void *d) __asm__("FUN_0922b15c");
int f0922b15c(char *self, int b, int c, void *d)
{
    Q q[4];
    int n = 4;
    memcpy(q, t868c, sizeof q);
    int out;
    if (!parse(d, q, 4))
        b = 1;
    else {
        n = lookup(q[3].value, 4, tb88dc, 5, &out);
        if (!out)
            b = 1;
    }
    CHBString s(q[0].value);
    CHBString s2(q[1].value);
    CHBString s3(q[2].value);
    return (*(int (**)(char *, int, CHBString &, CHBString &, CHBString &, int, int))(*(char **)self + 64 + 40))(self, b, s, s2, s3, n, c);
}
extern const Q t8598 __asm__("d_099e8598");
int f0922a954(char *self, int b, int c, void *d) __asm__("FUN_0922a954");
int f0922a954(char *self, int b, int c, void *d)
{
    Q q;
    memcpy(&q, &t8598, sizeof q);
    if (!b && (!parse(d, &q, 1) || (unsigned)q.ptr > 0x7fff)) {
        q.ptr = 0;
        b = 1;
    }
    return (*(int (**)(char *, int, short, int))(*(char **)self + 24))(self, b, q.ptr, c);
}
