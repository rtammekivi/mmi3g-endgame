/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P08331c48 {
    int x;
    int y;
};
void *g08331c48(void *a, int b, int c) __asm__("FUN_0832c590");
int cnt08331c48(void *a) __asm__("FUN_0832c550");
int h08331c48(void *x, int n, P08331c48 *t) __asm__("FUN_08331b24");
int f08331c48(void *a, P08331c48 *out) __asm__("FUN_08331c48");
int f08331c48(void *a, P08331c48 *out)
{
    void *x = g08331c48(a, 0, 0);
    P08331c48 t = { 0, 0 };
    int r = h08331c48(x, cnt08331c48(a) - 1, &t);
    if (r)
        *out = t;
    return r;
}

struct P08331ca8 {
    int x;
    int y;
};
void *g08331ca8(void *a, int b, int c) __asm__("FUN_0832c590");
int cnt08331ca8(void *a) __asm__("FUN_0832c550");
int h08331ca8(void *x, int n, P08331ca8 *t) __asm__("FUN_08331b24");
int f08331ca8(void *a, P08331ca8 *out) __asm__("FUN_08331ca8");
int f08331ca8(void *a, P08331ca8 *out)
{
    void *x = g08331ca8(a, 0, 0);
    P08331ca8 t = { 0, 0 };
    int r = h08331ca8(x, cnt08331ca8(a) - 1, &t);
    if (r)
        *out = t;
    return r;
}
