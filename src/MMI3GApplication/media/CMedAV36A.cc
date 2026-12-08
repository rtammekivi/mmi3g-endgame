/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN4PLstC1Ev=0x08073e7c _ZN4PLstD1Ev=0x0804d504 */
#include "CHBTrace.h"
#include "CHBString.h"

struct PLst {
    PLst();
    ~PLst();
    void append(const int &v) __asm__("FUN_0806bec8");
    int d[4];
};

void base087b2248(char *self) __asm__("FUN_08075388");
void sub087b2248a(char *self) __asm__("FUN_087b203c");
void sub087b2248b(char *self, const char *s) __asm__("FUN_09029b84");
void sub087b2248c(char *self) __asm__("FUN_0902da20");
void sub087b2248d(char *self) __asm__("FUN_087b18c0");
int sub087b2248e(const char *s) __asm__("FUN_087b20ac");
const char **sub087b2248f() __asm__("FUN_0804d424");
void sub087b2248g(char *self, PLst *l, CHBString *s) __asm__("FUN_0856f7c8");

extern char vt087b2248[] __asm__("d_0960be34");
extern const char s087b2248a[] __asm__("s_0960c0a4");
extern const char s087b2248b[] __asm__("s_0960c0b0");
extern const char s087b2248c[] __asm__("s_0960c0bc");
extern const CHBTraceInfo trace087b2248 __asm__("d_09cf9c14");

void ctor087b2248(char *self) __asm__("FUN_087b2248");
void ctor087b2248(char *self)
{
    base087b2248(self);
    sub087b2248a(self + 20);
    sub087b2248b(self + 36, s087b2248a);
    char *sa = self + 64;
    sub087b2248c(sa);
    *(char **)self = vt087b2248;
    *(char **)(self + 20) = vt087b2248 + 32;
    *(char **)(self + 36) = vt087b2248 + 52;
    *(char **)(self + 52) = vt087b2248 + 96;
    *(char **)sa = vt087b2248 + 120;
    *(short *)(self + 172) = 0x7fff;
    int *q = (int *)(self + 124);
    q[13] = 0;
    q[14] = 0;
    q[15] = 0;
    *(int *)(self + 188) = 0;
    *(int *)(self + 192) = 0;
    *(int *)(self + 196) = 0;
    *(int *)(self + 200) = 0;
    *(int *)(self + 204) = 0;
    *(int *)(self + 208) = 0;
    *(int *)(self + 212) = 0;
    *(int *)(self + 216) = 0;
    CHBTrace trace(&trace087b2248);
    sub087b2248d(self + 20);
    *(short *)(self + 172) = sub087b2248e(s087b2248b);
    trace.info(s087b2248c);
    PLst pl;
    int a = 53;
    pl.append(a);
    int b = 54;
    pl.append(b);
    int c = 82;
    pl.append(c);
    int d = 86;
    pl.append(d);
    CHBString s(*sub087b2248f());
    sub087b2248g(self + 36, &pl, &s);
}
