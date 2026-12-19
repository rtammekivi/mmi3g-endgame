/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S080fa8ec { int a, b; unsigned c; int d, e; int k; };
int f080fa8ec(const S080fa8ec *a, const S080fa8ec *b) __asm__("FUN_080fa8ec");
int f080fa8ec(const S080fa8ec *a, const S080fa8ec *b)
{
    if (a->k != b->k)
        return b->k > a->k;
    return a->c > b->c;
}
