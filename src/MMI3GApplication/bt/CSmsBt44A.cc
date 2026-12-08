/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08987980 __asm__("d_09d069b4");
extern const char m1_08987980[] __asm__("s_096fbf50");
extern const char m2_08987980[] __asm__("s_096fbf7c");
extern const char m3_08987980[] __asm__("s_096fbf8c");
extern const char m4_08987980[] __asm__("s_096fbfa0");
extern const char m5_08987980[] __asm__("s_096fba90");
extern const char m6_08987980[] __asm__("s_096fbfb4");

char *at44A(void *l, int i) __asm__("FUN_0832be04");
void ok44A(void *o) __asm__("FUN_09226438");
void clr44A(void *o, int v) __asm__("FUN_08993868");
void snd44A(void *o, int *l, int *m) __asm__("FUN_0913bda8");
void fin44A(void *o) __asm__("FUN_09226074");

typedef void (*Vc44A)(void *, int *);

void f08987980(char *self, int st, unsigned long long key, int *lst, int *flag) __asm__("FUN_08987980");
void f08987980(char *self, int st, unsigned long long key, int *lst, int *flag)
{
    CHBTrace trace(&trace08987980);
    if (st == 3) {
        if (*flag == 0) {
            if (key == 0x140023ULL) {
                trace.info(m1_08987980);
                unsigned short n = *lst;
                for (unsigned short i = 0; i < n; i++)
                    trace.info(m2_08987980, i, (unsigned char)*at44A(lst, i));
                if ((*at44A(lst, 2) > 3 && *at44A(lst, 2) <= 7) || (*at44A(lst, 2) > 11 && *at44A(lst, 2) <= 15)) {
                    trace.info(m3_08987980);
                    {
                        char *p = *(char **)(self + 28);
                        ok44A(*(void **)(p + 0x4f4));
                    }
                } else {
                    register int k __asm__("r9") = 0x4bc;
                    int t;
                    int a;
                    int b;
                    trace.info(m4_08987980);
                    clr44A(*(char **)(self + 28) + 0x3fc, 0);
                    char *q = *(char **)(self + 28);
                    char *vp = *(char **)q;
                    t = 0;
                    ((Vc44A) * (int *)(vp + 20))(q, &t);
                    *(int *)(*(char **)(*(char **)(self + 28) + k + 56) + 0x1fc + 56) = 0;
                    trace.info(m5_08987980);
                    char *r = *(char **)(self + 28);
                    snd44A(*(void **)(r + 0x5d4), (a = 1, &a), (b = 0, &b));
                    fin44A(*(void **)(*(char **)(self + 28) + k + 56));
                }
            }
        } else if (key == 0x140023ULL) {
            trace.error(m6_08987980);
        }
    }
}
