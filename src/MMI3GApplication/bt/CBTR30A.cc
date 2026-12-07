/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089724f4 __asm__("d_09d05f7c");
extern char vptr089724f4[] __asm__("d_096f1744");
void base089724f4(void *self, int a, int b, int c, int d, int e) __asm__("FUN_0896e960");
void member089724f4(void *self) __asm__("FUN_08962030");
void f089724f4(char *self, int a, int c, int d, int *e) __asm__("FUN_089724f4");

void f089724f4(char *self, int a, int c, int d, int *e)
{
    base089724f4(self, a, 4, 1, 1, c);
    *(char **)self = vptr089724f4;
    *(int *)(self + 24) = *e;
    *(int *)(self + 28) = d;
    member089724f4(self + 36);
    CHBTrace trace(&trace089724f4);
    *(int *)(self + 40) = *(int *)(self + 28);
    *(int *)(self + 44) = 0;
}

extern char vptr089c369c[] __asm__("d_0971cad0");
extern const char path089c369c[] __asm__("d_0971cae8");
void init089c369c(void *f) __asm__("FUN_08c781e8");
int open089c369c(const char *p, int fl) __asm__("FUN_0804cc5c");
void use089c369c(void *f, void *a) __asm__("FUN_089c33ee");
void end1089c369c(void *f) __asm__("FUN_089c3078");
void end2089c369c(void *f) __asm__("FUN_089c3468");
void f089c369c(char *self) __asm__("FUN_089c369c");

void f089c369c(char *self)
{
    char fr[32];
    init089c369c(self);
    *(char **)self = vptr089c369c;
    *(int *)(self + 44) = -1;
    int fd = open089c369c(path089c369c, 2);
    *(int *)(self + 44) = fd;
    if (fd != -1) {
        *(int *)(fr + 24) = 3;
        use089c369c(fr, fr + 24);
        end1089c369c(fr);
        end2089c369c(fr);
        return;
    }
    *(int *)(fr + 28) = 2;
    use089c369c(fr, fr + 28);
    end1089c369c(fr);
    end2089c369c(fr);
}

extern const char file0890e690[] __asm__("s_096c303c");
void assert0890e690(int line, const char *file) __asm__("FUN_08084cfc");
void *copy0890e690(void *d, const void *s, unsigned n) __asm__("FUN_08049910");
void f0890e690(char *dst, char *src, int n) __asm__("FUN_0890e690");

void f0890e690(char *dst, char *src, int n)
{
    int a = dst == 0;
    int b = src == 0;
    if (a | b)
        goto bad;
    if (n < 0) {
    bad:
        assert0890e690(51, file0890e690);
        return;
    }
    if (n-- > 0) {
        do {
            copy0890e690((char *)(n * 6 + (int)dst), (char *)(n * 6 + (int)src), 6);
        } while (n-- > 0);
    }
}
