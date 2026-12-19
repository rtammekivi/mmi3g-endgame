/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S0806435c { short a; unsigned short k; };
int f0806435c(void *, const S0806435c *a, const S0806435c *b) __asm__("FUN_0806435c");
int f0806435c(void *, const S0806435c *a, const S0806435c *b)
{
    if (a->k > b->k)
        return -1;
    return b->k > a->k;
}

struct S08085aa0 { short a; unsigned short k; };
int f08085aa0(void *, const S08085aa0 *a, const S08085aa0 *b) __asm__("FUN_08085aa0");
int f08085aa0(void *, const S08085aa0 *a, const S08085aa0 *b)
{
    if (a->k > b->k)
        return -1;
    return b->k > a->k;
}
