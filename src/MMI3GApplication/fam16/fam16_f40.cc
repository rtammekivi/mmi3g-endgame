/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int eq08467f9c(int, int, int) __asm__("FUN_08467f24");
int f08467f9c(int *a, int *b) __asm__("FUN_08467f9c");
int f08467f9c(int *a, int *b)
{
    int x = a[0];
    if (x == b[0]) {
        if (x == 0)
            return 1;
        return eq08467f9c(a[8 / 4], b[8 / 4], x);
    }
    return 0;
}

int eq084d3dd0(int, int, int) __asm__("FUN_084d3d7c");
int f084d3dd0(int *a, int *b) __asm__("FUN_084d3dd0");
int f084d3dd0(int *a, int *b)
{
    int x = a[0];
    if (x == b[0]) {
        if (x == 0)
            return 1;
        return eq084d3dd0(a[8 / 4], b[8 / 4], x);
    }
    return 0;
}
