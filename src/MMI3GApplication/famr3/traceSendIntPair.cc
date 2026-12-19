#include "CHBTrace.h"
struct S;
void *find(void *p) __asm__("FUN_086bd118");
void mk(void *m, void *x, int k) __asm__("FUN_086be548");
S &put(void *s, void *v) __asm__("FUN_08077954");
S &puti(S &s, const int &v) __asm__("FUN_0805e9f6");
void send(void *m, int k) __asm__("FUN_086be980");
void fin(void *m) __asm__("FUN_086be5a4");
extern const CHBTraceInfo ti086b4508 __asm__("d_09ce5080");
void f086b4508(char *self) __asm__("FUN_086b4508");
void f086b4508(char *self)
{
    CHBTrace t(&ti086b4508);
    void *x = find(self + 28);
    if (x) {
        char m[44];
        mk(m, x, 2);
        int a = 0;
        int b = 10;
        puti(puti(put(m + 4, self + 32), a), b);
        send(m, 0);
        fin(m);
    }
}
extern const CHBTraceInfo ti086b77dc __asm__("d_09ce50c8");
void f086b77dc(char *self) __asm__("FUN_086b77dc");
void f086b77dc(char *self)
{
    CHBTrace t(&ti086b77dc);
    void *x = find(self + 28);
    if (x) {
        char m[44];
        mk(m, x, 2);
        int a = 2;
        int b = 7;
        puti(puti(put(m + 4, self + 32), a), b);
        send(m, 0);
        fin(m);
    }
}
extern const CHBTraceInfo ti086ba7bc __asm__("d_09ce50ec");
void f086ba7bc(char *self) __asm__("FUN_086ba7bc");
void f086ba7bc(char *self)
{
    CHBTrace t(&ti086ba7bc);
    void *x = find(self + 28);
    if (x) {
        char m[44];
        mk(m, x, 2);
        int a = 1;
        int b = 2;
        puti(puti(put(m + 4, self + 32), a), b);
        send(m, 0);
        fin(m);
    }
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
