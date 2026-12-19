/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"
extern "C" void *memset(void *, int, unsigned);
struct Q {
    const char *name;
    int kind;
    int value;
    int ptr;
};
extern const CHBTraceInfo trace __asm__("d_09d83528");
int query(int a, int b, const char *t, Q *q, int n) __asm__("FUN_09229adc");
extern const char s82f0[] __asm__("s_099e82f0");
extern const char s8308[] __asm__("s_099e8308");
extern const char s85a8[] __asm__("s_099e85a8");
extern const char s8310[] __asm__("s_099e8310");
extern const char s84f8[] __asm__("s_099e84f8");
extern const char s8540[] __asm__("s_099e8540");
extern const char s8554[] __asm__("s_099e8554");
extern const char t754c[] __asm__("d_099e754c");
extern const char t755c[] __asm__("s_099e755c");
extern const char t7644[] __asm__("s_099e7644");
extern const char t76c8[] __asm__("s_099e76c8");
extern const char t76e0[] __asm__("s_099e76e0");
extern const char t75cc[] __asm__("s_099e75cc");
extern const char t76f8[] __asm__("s_099e76f8");
int find(void *self, int **x, const char *tag, Q *q, int n) __asm__("FUN_09229914");
int send(void *self, int *x, int b, const char *tag, void *p) __asm__("FUN_09229a34");
extern const char t7584[] __asm__("s_099e7584");
extern const char s856c[] __asm__("s_099e856c");
extern const char s8578[] __asm__("s_099e8578");
extern const char s8584[] __asm__("s_099e8584");
extern const char tb89a4[] __asm__("d_099e89a4");
int h(int v, const char *t, int n) __asm__("FUN_092294ec");
int f0922a8c0(char *self, int b) __asm__("FUN_0922a8c0");
int f0922a8c0(char *self, int b)
{
    CHBTrace t(&trace);
    int *x;
    if (find(self, &x, t7584, 0, 0) == 1) {
        x[0] = 3;
        x[2] = *(int *)(self + 144);
        return send(self, x, b, t7584, 0);
    }
    return 0;
}
int f0922a7c8(char *self, int b, int c, int d, unsigned char e) __asm__("FUN_0922a7c8");
int f0922a7c8(char *self, int b, int c, int d, unsigned char e)
{
    Q q[3];
    memset(&q[0], 0, sizeof q[0]);
    q[0].name = s856c;
    q[0].kind = 1;
    memset(&q[1], 0, sizeof q[1]);
    q[1].name = s8578;
    q[1].kind = 3;
    memset(&q[2], 0, sizeof q[2]);
    q[2].name = s8584;
    q[2].kind = 3;
    q[0].value = h(c, tb89a4, 3);
    q[1].ptr = e;
    q[2].ptr = d;
    CHBTrace t(&trace);
    int *x;
    if (find(self, &x, t7584, q, 3) == 1)
        return send(self, x, b, t7584, self + 144);
    return 0;
}
