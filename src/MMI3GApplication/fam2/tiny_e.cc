/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g08545b08(int *, int *) __asm__("FUN_08545ac8");
int *f08545b08(int *a, int *b) __asm__("FUN_08545b08");
int *f08545b08(int *a, int *b)
{
    if (a != b) {
        g08545b08(a, b);
        a[14] = b[14];
    }
    return a;
}

int g085ca328(int *, int *) __asm__("FUN_080641d0");
int *f085ca328(int *a, int *b) __asm__("FUN_085ca328");
int *f085ca328(int *a, int *b)
{
    if (a != b) {
        g085ca328(a, b);
        a[1] = b[1];
    }
    return a;
}

int g085ef0c4(int *, int *) __asm__("FUN_085ef084");
int *f085ef0c4(int *a, int *b) __asm__("FUN_085ef0c4");
int *f085ef0c4(int *a, int *b)
{
    if (a != b) {
        g085ef0c4(a, b);
        a[14] = b[14];
    }
    return a;
}
