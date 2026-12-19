/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct G0829c76c { int a, b; };
extern G0829c76c g0829c76c __asm__("d_09a32d70");
int f0829c76c(int *pa, int *pb) __asm__("FUN_0829c76c");
int f0829c76c(int *pa, int *pb)
{
    if (pb)
        *pb = g0829c76c.b;
    if (pa)
        *pa = g0829c76c.a;
    return g0829c76c.b != 0;
}

struct G0829c79c { int a, b; };
extern G0829c79c g0829c79c __asm__("d_09cafd18");
int f0829c79c(int *pa, int *pb) __asm__("FUN_0829c79c");
int f0829c79c(int *pa, int *pb)
{
    if (pb)
        *pb = g0829c79c.b;
    if (pa)
        *pa = g0829c79c.a;
    return g0829c79c.b != 0;
}
