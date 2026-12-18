/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f0833d5f6(char *self, int v) __asm__("FUN_0833d5f6");
void f0833d5f6(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 256;
    else
        *(unsigned int *)(self + 4) &= ~256u;
}

void f0833d630(char *self, int v) __asm__("FUN_0833d630");
void f0833d630(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 4096;
    else
        *(unsigned int *)(self + 4) &= ~4096u;
}

void f0833d66c(char *self, int v) __asm__("FUN_0833d66c");
void f0833d66c(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 2048;
    else
        *(unsigned int *)(self + 4) &= ~2048u;
}

void f0833d6a8(char *self, int v) __asm__("FUN_0833d6a8");
void f0833d6a8(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 512;
    else
        *(unsigned int *)(self + 4) &= ~512u;
}

void f0833d6e4(char *self, int v) __asm__("FUN_0833d6e4");
void f0833d6e4(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 1024;
    else
        *(unsigned int *)(self + 4) &= ~1024u;
}

void f0833d720(char *self, int v) __asm__("FUN_0833d720");
void f0833d720(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 8192;
    else
        *(unsigned int *)(self + 4) &= ~8192u;
}

void f0833d75c(char *self, int v) __asm__("FUN_0833d75c");
void f0833d75c(char *self, int v)
{
    if (v)
        *(unsigned int *)(self + 4) |= 16384;
    else
        *(unsigned int *)(self + 4) &= ~16384u;
}
