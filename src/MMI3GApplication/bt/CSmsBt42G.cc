/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0897f044 __asm__("d_09d062c0");
extern const char msgA0897f044[] __asm__("s_096f5fb4");
extern const char msgB0897f044[] __asm__("s_096f6008");
extern const char msgC0897f044[] __asm__("s_096f6050");
extern const char msgD0897f044[] __asm__("s_096f6094");
extern const char msgE0897f044[] __asm__("s_096f60c8");
extern const char msgF0897f044[] __asm__("s_096f60fc");
extern const char msgG0897f044[] __asm__("s_096f6130");

int s1_42G(char *self) __asm__("FUN_0897e77c");
int s2_42G(char *self) __asm__("FUN_0897efe4");
int s3_42G(char *self) __asm__("FUN_0897e5f4");
int s4_42G(char *self) __asm__("FUN_0897e7dc");
void send42G(void *o, int *v) __asm__("FUN_0921c1a4");
int t1_42G(void *o) __asm__("FUN_0897c110");
int t2_42G(void *o) __asm__("FUN_0897c14c");
int t3_42G(void *o) __asm__("FUN_0897c1c4");
int t4_42G(void *o) __asm__("FUN_0897c098");
int t5_42G(void *o) __asm__("FUN_0897c0d4");

typedef void (*Fn42G)(char *, int *);

void f0897f044(char *self) __asm__("FUN_0897f044");
void f0897f044(char *self)
{
    CHBTrace trace(&trace0897f044);
    int l4, l8, l12, l16, l20, l24;
    if ((*(unsigned char *)(self + 116) >> 2) & 1) {
        if (s1_42G(self) == 1) {
            l4 = 5;
            send42G(*(void **)(self + 0x5d0), &l4);
            t1_42G(*(void **)(self + 0x4e4));
            trace.info(msgA0897f044);
            goto end;
        }
        if (s2_42G(self) == 1) {
            l8 = 5;
            send42G(*(void **)(self + 0x5d0), &l8);
            t2_42G(*(void **)(self + 0x4e4));
            trace.info(msgB0897f044);
            goto end;
        }
        trace.info(msgC0897f044);
    }
    {
        int a0 = s3_42G(self);
        int b0 = s4_42G(self);
        int a = a0 > 0;
        int b = b0 > 0;
        if (a & b) {
            l12 = 5;
            send42G(*(void **)(self + 0x5d0), &l12);
            t3_42G(*(void **)(self + 0x4e4));
            trace.info(msgD0897f044);
        } else if (__builtin_expect(a > 0, 0)) {
            l16 = 5;
            send42G(*(void **)(self + 0x5d0), &l16);
            t4_42G(*(void **)(self + 0x4e4));
            trace.info(msgE0897f044);
        } else if (b > 0) {
            l20 = 5;
            send42G(*(void **)(self + 0x5d0), &l20);
            t5_42G(*(void **)(self + 0x4e4));
            trace.info(msgF0897f044);
        } else {
            trace.error(msgG0897f044);
            l24 = 7;
            ((Fn42G) * (int *)(*(char **)self + 0xe8))(self, &l24);
        }
    }
end:;
}
