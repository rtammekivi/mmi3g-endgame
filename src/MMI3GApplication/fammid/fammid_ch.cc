/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08338a58 {
    int w[4];
};
struct A08338a58 {
    B08338a58 b;
    char c;
};
void f08338a58(char *self, const char *o) __asm__("FUN_08338a58");
void f08338a58(char *self, const char *o)
{
    *(int *)self = 0x948ae50;
    B08338a58 *d = (B08338a58 *)(self + 4);
    const B08338a58 *s = (const B08338a58 *)(o + 4);
    ((A08338a58 *)d)->c = ((const A08338a58 *)s)->c;
    d->w[0] = s->w[0];
    d->w[1] = s->w[1];
    d->w[2] = s->w[2];
    d->w[3] = s->w[3];
    *(int *)(self + 24) = *(const int *)(o + 24);
    *(int *)(self + 28) = *(const int *)(o + 28);
    *(int *)(self + 32) = *(const int *)(o + 32);
    *(int *)(self + 36) = *(const int *)(o + 36);
}

struct B08338aa4 {
    int w[4];
};
struct A08338aa4 {
    B08338aa4 b;
    char c;
};
void f08338aa4(char *self, const char *o) __asm__("FUN_08338aa4");
void f08338aa4(char *self, const char *o)
{
    *(int *)self = 0x948ae50;
    B08338aa4 *d = (B08338aa4 *)(self + 4);
    const B08338aa4 *s = (const B08338aa4 *)(o + 4);
    ((A08338aa4 *)d)->c = ((const A08338aa4 *)s)->c;
    d->w[0] = s->w[0];
    d->w[1] = s->w[1];
    d->w[2] = s->w[2];
    d->w[3] = s->w[3];
    *(int *)(self + 24) = *(const int *)(o + 24);
    *(int *)(self + 28) = *(const int *)(o + 28);
    *(int *)(self + 32) = *(const int *)(o + 32);
    *(int *)(self + 36) = *(const int *)(o + 36);
}
