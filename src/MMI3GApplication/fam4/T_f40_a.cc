/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int eq086c5fa4(int, int, int) __asm__("FUN_086c5f2c");
int f086c5fa4(int *a, int *b) __asm__("FUN_086c5fa4");
int f086c5fa4(int *a, int *b)
{
    int x = a[0];
    if (x == b[0]) {
        if (x == 0)
            return 1;
        return eq086c5fa4(a[8 / 4], b[8 / 4], x);
    }
    return 0;
}
