/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f0833db24(char *self, int v) __asm__("FUN_0833db24");
void f0833db24(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 1;
    else
        *(unsigned int *)(self + 8) &= ~1u;
}

void f0833db64(char *self, int v) __asm__("FUN_0833db64");
void f0833db64(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 2;
    else
        *(unsigned int *)(self + 8) &= ~2u;
}

void f0833dba4(char *self, int v) __asm__("FUN_0833dba4");
void f0833dba4(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 4;
    else
        *(unsigned int *)(self + 8) &= ~4u;
}

void f0833dbe4(char *self, int v) __asm__("FUN_0833dbe4");
void f0833dbe4(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 8;
    else
        *(unsigned int *)(self + 8) &= ~8u;
}

void f0833dc28(char *self, int v) __asm__("FUN_0833dc28");
void f0833dc28(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 16;
    else
        *(unsigned int *)(self + 8) &= ~16u;
}

void f0833dc6c(char *self, int v) __asm__("FUN_0833dc6c");
void f0833dc6c(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 32;
    else
        *(unsigned int *)(self + 8) &= ~32u;
}

void f0833dcb0(char *self, int v) __asm__("FUN_0833dcb0");
void f0833dcb0(char *self, int v)
{
    *(unsigned int *)(self + 4) |= 2147483648u;
    if (v)
        *(unsigned int *)(self + 8) |= 64;
    else
        *(unsigned int *)(self + 8) &= ~64u;
}
