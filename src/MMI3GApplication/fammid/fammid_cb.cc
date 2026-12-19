/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08338950 {
    int w[4];
};
struct A08338950 {
    B08338950 b;
    char c;
};
void f08338950(char *self, const A08338950 &a, int x, int y, int z, int u) __asm__("FUN_08338950");
void f08338950(char *self, const A08338950 &a, int x, int y, int z, int u)
{
    *(int *)self = 0x948ae50;
    B08338950 *d = (B08338950 *)(self + 4);
    ((A08338950 *)d)->c = a.c;
    d->w[0] = a.b.w[0];
    d->w[1] = a.b.w[1];
    d->w[2] = a.b.w[2];
    d->w[3] = a.b.w[3];
    *(int *)(self + 24) = x;
    *(int *)(self + 28) = y;
    *(int *)(self + 32) = z;
    *(int *)(self + 36) = u;
}

struct B08338994 {
    int w[4];
};
struct A08338994 {
    B08338994 b;
    char c;
};
void f08338994(char *self, const A08338994 &a, int x, int y, int z, int u) __asm__("FUN_08338994");
void f08338994(char *self, const A08338994 &a, int x, int y, int z, int u)
{
    *(int *)self = 0x948ae50;
    B08338994 *d = (B08338994 *)(self + 4);
    ((A08338994 *)d)->c = a.c;
    d->w[0] = a.b.w[0];
    d->w[1] = a.b.w[1];
    d->w[2] = a.b.w[2];
    d->w[3] = a.b.w[3];
    *(int *)(self + 24) = x;
    *(int *)(self + 28) = y;
    *(int *)(self + 32) = z;
    *(int *)(self + 36) = u;
}
