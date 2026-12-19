/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int test0821c8dc(void *a, void *b) __asm__("FUN_0821c6dc");
void set0821c8dc(void *c, int v) __asm__("FUN_0820db34");
void f0821c8dc(void *a, void *b, void *c) __asm__("FUN_0821c8dc");
void f0821c8dc(void *a, void *b, void *c)
{
    if (test0821c8dc(a, b))
        set0821c8dc(c, 0);
    else
        set0821c8dc(c, -1);
}

int test0821d2f8(void *a, void *b) __asm__("FUN_0821d240");
void set0821d2f8(void *c, int v) __asm__("FUN_0820db34");
void f0821d2f8(void *a, void *b, void *c) __asm__("FUN_0821d2f8");
void f0821d2f8(void *a, void *b, void *c)
{
    if (test0821d2f8(a, b))
        set0821d2f8(c, 0);
    else
        set0821d2f8(c, -1);
}

int test0822003c(void *a, void *b) __asm__("FUN_0821fdbc");
void set0822003c(void *c, int v) __asm__("FUN_0820db34");
void f0822003c(void *a, void *b, void *c) __asm__("FUN_0822003c");
void f0822003c(void *a, void *b, void *c)
{
    if (test0822003c(a, b))
        set0822003c(c, 0);
    else
        set0822003c(c, -1);
}
