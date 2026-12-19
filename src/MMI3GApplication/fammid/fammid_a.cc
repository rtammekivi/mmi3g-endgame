/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S0833df4c { int a; unsigned b; unsigned c; };
void f0833df4c(S0833df4c *s, int on) __asm__("FUN_0833df4c");
void f0833df4c(S0833df4c *s, int on)
{
    unsigned *p = (unsigned *)((char *)s + 4);
    unsigned *q = (unsigned *)((char *)s + 8);
    *p |= 0x80000000u;
    if (on)
        *q |= 0x8000u;
    else
        *q &= 0xffff7fffu;
}

struct S0833df9c { int a; unsigned b; unsigned c; };
void f0833df9c(S0833df9c *s, int on) __asm__("FUN_0833df9c");
void f0833df9c(S0833df9c *s, int on)
{
    unsigned *p = (unsigned *)((char *)s + 4);
    unsigned *q = (unsigned *)((char *)s + 8);
    *p |= 0x80000000u;
    if (on)
        *q |= 0x10000u;
    else
        *q &= 0xfffeffffu;
}

struct S0833dfe8 { int a; unsigned b; unsigned c; };
void f0833dfe8(S0833dfe8 *s, int on) __asm__("FUN_0833dfe8");
void f0833dfe8(S0833dfe8 *s, int on)
{
    unsigned *p = (unsigned *)((char *)s + 4);
    unsigned *q = (unsigned *)((char *)s + 8);
    *p |= 0x80000000u;
    if (on)
        *q |= 0x20000u;
    else
        *q &= 0xfffdffffu;
}

struct S0833e038 { int a; unsigned b; unsigned c; };
void f0833e038(S0833e038 *s, int on) __asm__("FUN_0833e038");
void f0833e038(S0833e038 *s, int on)
{
    unsigned *p = (unsigned *)((char *)s + 4);
    unsigned *q = (unsigned *)((char *)s + 8);
    *p |= 0x80000000u;
    if (on)
        *q |= 0x40000u;
    else
        *q &= 0xfffbffffu;
}

struct S0833e088 { int a; unsigned b; unsigned c; };
void f0833e088(S0833e088 *s, int on) __asm__("FUN_0833e088");
void f0833e088(S0833e088 *s, int on)
{
    unsigned *p = (unsigned *)((char *)s + 4);
    unsigned *q = (unsigned *)((char *)s + 8);
    *p |= 0x80000000u;
    if (on)
        *q |= 0x80000u;
    else
        *q &= 0xfff7ffffu;
}
