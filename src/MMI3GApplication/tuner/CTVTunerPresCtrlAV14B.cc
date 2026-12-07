/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tid90 __asm__("d_09d088ec");
extern const char sd90_0[] __asm__("s_0971937c");
extern const char sd90_1[] __asm__("s_09719398");
extern const char sd90_2[] __asm__("s_097193b4");
extern const char sd90_3[] __asm__("s_097193d0");
char *a0904fc98(int p) __asm__("FUN_0904fc98");
unsigned b0809d03c(char *p) __asm__("FUN_0809d03c");
void c089b7d10(char *self, int v) __asm__("FUN_089b7d10");
void d089b7c7c(char *self, const unsigned *p) __asm__("FUN_089b7c7c");

void f089b7d90(char *self) __asm__("FUN_089b7d90");
void f089b7d90(char *self)
{
    CHBTrace trace(&tid90);
    unsigned st = b0809d03c(a0904fc98(*(int *)(self + 0xc0)) + 0x1d8);
    switch (st) {
    case 0:
        trace.info(sd90_0);
        break;
    case 1:
        trace.info(sd90_1);
        break;
    case 2:
        trace.info(sd90_2);
        break;
    case 3:
        trace.info(sd90_3);
        break;
    default:
        break;
    }
    unsigned v3, w3, v4, w4, v5, w5;
    switch (*(int *)(self + 0xc4)) {
    case 3:
        if (st == 2) {
            c089b7d10(self, 4);
            v3 = 0;
            d089b7c7c(self, &v3);
            w3 = st;
            (*(void (**)(char *, unsigned *))(*(char **)(self + 20) + 20))(self + 20, &w3);
        }
        break;
    case 4:
        if (st == 0) {
            c089b7d10(self, 1);
            v4 = 1;
            d089b7c7c(self, &v4);
            w4 = st;
            (*(void (**)(char *, unsigned *))(*(char **)(self + 20) + 20))(self + 20, &w4);
        }
        break;
    case 5:
        int f = st == 3 || st == 0;
        if (f) {
            c089b7d10(self, 1);
            v5 = 2;
            d089b7c7c(self, &v5);
            char *vt = *(char **)(self + 20);
            w5 = 0;
            (*(void (**)(char *, unsigned *))(vt + 20))(self + 20, &w5);
        }
        break;
    default:
        break;
    }
}

extern const CHBTraceInfo ti7910 __asm__("d_09d088b0");
extern const char sinfo7910[] __asm__("s_09719238");
extern const char swarn7910[] __asm__("s_09719254");
extern const short lim7910 __asm__("d_09d0885e");
int a089b766e(char *p) __asm__("FUN_089b766e");
char *b089b7834(char *p) __asm__("FUN_089b7834");

void f089b7910(char *self) __asm__("FUN_089b7910");
void f089b7910(char *self)
{
    CHBTrace trace(&ti7910);
    if (a089b766e(self + 0xcc) == 1) {
        short v = *(short *)(b089b7834(self + 0xe0) + 24);
        trace.info(sinfo7910, v);
        if (v >= 0 && v <= lim7910) {
            (*(void (**)(char *, int))(*(char **)(self + 20) + 16))(self + 20, v);
        } else {
            trace.warning(swarn7910, v);
            (*(void (**)(char *, int))(*(char **)(self + 20) + 16))(self + 20, 0);
        }
    }
}
