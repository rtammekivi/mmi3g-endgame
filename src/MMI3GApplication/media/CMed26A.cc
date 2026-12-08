/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN5T05bcC1Ev=0x091825b2 _ZN5T05bcD1Ev=0x091825ec */
#include "CHBString.h"
#include "CHBTrace.h"

extern const char *g09cf7f90 __asm__("d_09cf7f90");
void a087a4cae(void *p) __asm__("FUN_087a4cae");
int r0852bdc0(void *o, void *a, const CHBString &s) __asm__("FUN_0852bdc0");
void b087a9264(void *p) __asm__("FUN_087a9264");

void f08774d3c(char *self) __asm__("FUN_08774d3c");
void f08774d3c(char *self)
{
    a087a4cae(self + 0x1adc);
    {
        CHBString s(g09cf7f90 + 17);
        r0852bdc0(*(void **)(self + 0x334), self + 0x270, s);
    }
    b087a9264(self + 0x33c);
}

struct T05bc {
    int a, b, c;
    T05bc();
    ~T05bc();
};
struct P05bc { int a, b; };
void *e087805bc(void *l, int i) __asm__("FUN_08778058");
extern const CHBTraceInfo t087805bc __asm__("d_09cf84ec");
extern const char s087805bca[] __asm__("s_095edf7c");
extern const char s087805bcb[] __asm__("s_095edf90");

void f087805bc(char *self, int i) __asm__("FUN_087805bc");
void f087805bc(char *self, int i)
{
    CHBTrace trace(&t087805bc);
    char *l = self + 0xd8;
    int n = *(int *)l;
    if (n > i) {
        if (i < 0)
            goto bad;
        T05bc t;
        *(P05bc *)&t = *(P05bc *)e087805bc(l, i);
        t.c = *(int *)((char *)e087805bc(l, i) + 8);
        trace.info(s087805bca, i);
        (*(void (**)(char *, T05bc *, int *))(*(char **)self + 156))(self, &t, &t.c);
        goto end;
    }
bad:
    trace.warning(s087805bcb, i, n);
end:;
}

struct W08777974 { int a, b; };
struct V08777974 { char c[4]; };
char *e08777974(void *l, int i) __asm__("FUN_0877793c");
extern const CHBTraceInfo t08777974 __asm__("d_09cf7e4c");
extern const char s08777974[] __asm__("s_095e97e4");

void f08777974(char *self) __asm__("FUN_08777974");
void f08777974(char *self)
{
    CHBTrace trace(&t08777974);
    char *l = self + 0xe0;
    for (int i = 0; i < *(int *)l; i++) {
        if (trace.isEnabled(64)) {
            const long long &k = *(long long *)e08777974(l, i);
            const char *a = *(char **)(e08777974(l, i) + 8) + 17;
            const char *b = *(char **)(e08777974(l, i) + 12) + 17;
            const int &c = *(int *)(e08777974(l, i) + 16);
            const int &d = *(int *)(e08777974(l, i) + 24);
            trace.debug(s08777974, k, a, b, c, d);
        }
    }
}
