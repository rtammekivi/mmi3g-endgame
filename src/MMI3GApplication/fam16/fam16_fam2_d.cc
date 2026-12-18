/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int *g08880974(int *, int *) __asm__("FUN_080641d0");
int *f08880974(int *a, int *b) __asm__("FUN_08880974");
int *f08880974(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g08880974(a + 1, b);
    }
    return a;
}

int *g088a46e4(int *, int *) __asm__("FUN_080641d0");
int *f088a46e4(int *a, int *b) __asm__("FUN_088a46e4");
int *f088a46e4(int *a, int *b)
{
    if (a != b) {
        *a = *b++;
        g088a46e4(a + 1, b);
    }
    return a;
}
