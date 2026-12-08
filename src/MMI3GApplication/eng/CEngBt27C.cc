/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int get08900004(char *, int, int *, const int *, const long long *) __asm__("FUN_088ffa34");
int col08900004(int, int) __asm__("FUN_08049248");
int val08900004(int, int) __asm__("FUN_0804bcf0");
int fin08900004(int) __asm__("FUN_0804a048");
int str08900004(int, int) __asm__("FUN_0804a128");
int asg08900004(int *, int) __asm__("FUN_0806a1b8");

extern const CHBTraceInfo i08900004 __asm__("d_09d03338");
extern const char m08900004[] __asm__("s_096babbc");
extern const char n08900004[] __asm__("s_096babe8");

int f08900004(char *self, const int *a, const long long *b, int *out) __asm__("FUN_08900004");
int f08900004(char *self, const int *a, const long long *b, int *out)
{
    CHBTrace t(&i08900004);
    t.info(m08900004, *b);
    int h = 0;
    int ok;
    if (get08900004(self, *(int *)(self + 64 + 16), &h, a, b) > 0 && col08900004(h, 2) == 1) {
        ok = 1;
        *out = val08900004(h, 2);
        t.info(n08900004, *out);
    } else {
        ok = 0;
    }
    if (h)
        fin08900004(h);
    return ok;
}

int get088ffd40(char *, int, int *, const int *, const long long *) __asm__("FUN_088ffb8c");
int bind088ffd40(int, int, int) __asm__("FUN_08048f38");
int step088ffd40(int) __asm__("FUN_0804ad84");

extern const CHBTraceInfo i088ffd40 __asm__("d_09d03344");
extern const char m088ffd40[] __asm__("s_096ba8ec");

int f088ffd40(char *self, const int *a, const long long *b, const int *c) __asm__("FUN_088ffd40");
int f088ffd40(char *self, const int *a, const long long *b, const int *c)
{
    CHBTrace t(&i088ffd40);
    int ok = 0;
    t.info(m088ffd40, *b, *c);
    int h = 0;
    int r = get088ffd40(self, *(int *)(self + 64 + 16), &h, a, b);
    if (r > 0)
        ok = bind088ffd40(h, 1, *c) == 0;
    else if (r == 0)
        ok = bind088ffd40(h, 3, *c) == 0;
    if (ok)
        ok = ok & -(step088ffd40(h) == 101);
    if (h)
        fin08900004(h);
    return ok;
}

extern const CHBTraceInfo i089003a4 __asm__("d_09d03320");
extern const char m089003a4[] __asm__("s_096badb8");
extern const char n089003a4[] __asm__("s_096bade8");

int f089003a4(char *self, const int *a, const long long *b, int *out) __asm__("FUN_089003a4");
int f089003a4(char *self, const int *a, const long long *b, int *out)
{
    CHBTrace t(&i089003a4);
    t.info(m089003a4, *b);
    int h = 0;
    int ok;
    if (get08900004(self, *(int *)(self + 64 + 24), &h, a, b) > 0 && col08900004(h, 2) == 3) {
        asg08900004(out, str08900004(h, 2));
        if (t.isEnabled(64))
            t.debug(n089003a4, *out + 17);
        ok = 1;
    } else {
        ok = 0;
    }
    if (h)
        fin08900004(h);
    return ok;
}
