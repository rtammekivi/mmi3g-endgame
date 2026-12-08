/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1TC1Eiii=0x0865baf0 _ZN1TD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
struct T {
    T(int, int, int);
    ~T();
    int m_[5];
};
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");

extern const CHBTraceInfo ti08668c14 __asm__("d_09ce3768");
extern const char str08668c14[] __asm__("s_095b35f8");
void s08668c14(char *) __asm__("FUN_086689c8");
void f08668c14(char *self) __asm__("FUN_08668c14");
void f08668c14(char *self)
{
    CHBTrace t(&ti08668c14);
    G g(*(const void **)(self + 1616));
    t.info(str08668c14);
    s08668c14(self + 1504);
}

int a08660f94(char *, int *) __asm__("FUN_08660f50");
int *b08660f94(char *, int) __asm__("FUN_0865d524");
extern const char str08660f94[] __asm__("s_095b324c");
int f08660f94(char *self, int a) __asm__("FUN_08660f94");
int f08660f94(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 388;
    int i = a08660f94(s, &a);
    if (i == -1)
        hbAssertFailed(1215, str08660f94);
    return *b08660f94(s, i);
}

int a0866182c(char *, int *) __asm__("FUN_086617e8");
char *b0866182c(char *, int) __asm__("FUN_0865d634");
char f0866182c(char *self, int a) __asm__("FUN_0866182c");
char f0866182c(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 292;
    int i = a0866182c(s, &a);
    if (i == -1)
        return -1;
    return *b0866182c(s, i);
}

char *s0865cb10(char *, int) __asm__("FUN_0865c868");
int p0865cb10() __asm__("FUN_08681224");
int q0865cb10(int) __asm__("FUN_08676c88");
int r0865cb10(int, char *, unsigned char) __asm__("FUN_08658474");
int f0865cb10(char *self, int a) __asm__("FUN_0865cb10");
int f0865cb10(char *self, int a)
{
    G g(*(const void **)(self + 1616));
    char *p = s0865cb10(self + 4, a);
    return r0865cb10(q0865cb10(p0865cb10()), p, *(unsigned char *)(p + 12));
}

void s08661f2c(char *, int *, T *) __asm__("FUN_08661ec8");
void f08661f2c(char *self, int a, int b, int c) __asm__("FUN_08661f2c");
void f08661f2c(char *self, int a, int b, int c)
{
    G g(*(const void **)(self + 1616));
    T t(b, c, 0);
    s08661f2c(self + 48, &a, &t);
}

int *s0866215c(char *, int) __asm__("FUN_0865c730");
void t0866215c(char *, int) __asm__("FUN_086620f0");
void f0866215c(char *self, int key) __asm__("FUN_0866215c");
void f0866215c(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    for (int i = *(int *)(self + 472) - 1; i >= 0; i--) {
        char *s = self + 472;
        if (key == s0866215c(s, i)[1])
            t0866215c(s, i);
    }
}
