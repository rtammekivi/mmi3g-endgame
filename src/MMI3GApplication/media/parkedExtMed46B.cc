/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*Fn)(void *);

extern const CHBTraceInfo t085db7f0 __asm__("d_09ce1a98");
extern const char s11[] __asm__("s_0958fcac");
extern const char s11a[] __asm__("s_0958fce4");
extern const char s11b[] __asm__("s_0958fd00");
extern const char s12a[] __asm__("s_0958fd24");
extern const char s12b[] __asm__("s_0958fd5c");
extern const char s4[] __asm__("s_0958fda0");
extern const char s3[] __asm__("s_0958fde0");
extern const char s8[] __asm__("s_0958fe1c");
extern const char s9[] __asm__("s_0958fe58");
extern const char s10[] __asm__("s_0958fe98");
extern const char s13[] __asm__("s_0958fed4");
extern const char s14[] __asm__("s_0958ff10");
extern const char s26[] __asm__("s_0958ff4c");
extern const char s5[] __asm__("s_0958ff88");
extern const char sdef[] __asm__("s_0958ffc8");

void a085d3f40(char *self) __asm__("FUN_085d3f40");
char *g085db7f0(void *o) __asm__("FUN_0874fdd8");
int h085d1e5c(char *p, int v) __asm__("FUN_085d1e5c");
int h08c5ae20(char *p, int v) __asm__("FUN_08c5ae20");
void b085da480(char *p) __asm__("FUN_085da480");
void b085dace0(char *p) __asm__("FUN_085dace0");
void b085d6420(char *p) __asm__("FUN_085d6420");
void c085db51c(char *self, const char *ev) __asm__("FUN_085db51c");
void c085db234(char *self, const char *ev) __asm__("FUN_085db234");

void f085db7f0(char *self, const char *ev) __asm__("FUN_085db7f0");

void f085db7f0(char *self, const char *ev)
{
    CHBTrace trace(&t085db7f0);
    int v = *(int *)(ev + 20);
    switch (v) {
    case 11:
        trace.info(s11);
        *(int *)(self + 0x140) = 1;
        a085d3f40(self);
        if (*(void **)(self + 44)) {
            if (!h085d1e5c(g085db7f0(*(void **)(self + 44)), 1))
                trace.error(s11a);
            if (!h08c5ae20(g085db7f0(*(void **)(self + 44)), 1))
                trace.error(s11b);
        }
        break;
    case 12: {
        int *q = (int *)(self + 0xfc);
        trace.info(s12a);
        *(int *)(self + 0x13c) = 1;
        q[13] = 1;
        q[11] = 3;
        (*(Fn *)(*(int *)self + 44))(self);
        trace.info(s12b);
        *(int *)(self + 148) = -1;
        *(int *)(self + 152) = 0;
        *(int *)(self + 120) = 0;
        *(int *)(self + 124) = 0;
        b085da480(self + 0x9c);
        b085dace0(self + 0xec);
        b085d6420(self + 56);
        break;
    }
    case 1:
    case 7:
        c085db51c(self, ev);
        break;
    case 4:
        trace.error(s4, *(unsigned short *)(ev + 26));
        c085db234(self, ev);
        __asm__ volatile("" : : "r"(ev));
        break;
    case 3:
        trace.error(s3, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 8:
        trace.error(s8, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 9:
        trace.error(s9, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 10:
        trace.error(s10, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 13:
        trace.error(s13, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 14:
        trace.error(s14, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 26:
        trace.error(s26, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    case 5:
    case 6:
        if (trace.isEnabled(64))
            trace.debug(s5, *(unsigned short *)(ev + 26));
        __asm__ volatile("" : : "r"(ev));
        break;
    default:
        trace.error(sdef, v);
        break;
    }
}
