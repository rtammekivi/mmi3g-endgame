/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f0833d552(char *self, int v) __asm__("FUN_0833d552");
void f0833d552(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 32;
    else
        *(unsigned int *)(self + 4) &= ~32u;
}

void f0833d588(char *self, int v) __asm__("FUN_0833d588");
void f0833d588(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 64;
    else
        *(unsigned int *)(self + 4) &= ~64u;
}

void f0833da1e(char *self, int v) __asm__("FUN_0833da1e");
void f0833da1e(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 1;
    else
        *(unsigned int *)(self + 4) &= ~1u;
}

void f0833da50(char *self, int v) __asm__("FUN_0833da50");
void f0833da50(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 2;
    else
        *(unsigned int *)(self + 4) &= ~2u;
}

void f0833da84(char *self, int v) __asm__("FUN_0833da84");
void f0833da84(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 4;
    else
        *(unsigned int *)(self + 4) &= ~4u;
}

void f0833dab8(char *self, int v) __asm__("FUN_0833dab8");
void f0833dab8(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 8;
    else
        *(unsigned int *)(self + 4) &= ~8u;
}

void f0833daee(char *self, int v) __asm__("FUN_0833daee");
void f0833daee(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 16;
    else
        *(unsigned int *)(self + 4) &= ~16u;
}
