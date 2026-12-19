/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08305cf8 {
    int a;
    int b;
    ~R08305cf8() {}
};
void g08305cf8(void *x, void *y, int c) __asm__("FUN_08077670");
R08305cf8 f08305cf8(int *x) __asm__("FUN_08305cf8");
R08305cf8 f08305cf8(int *x)
{
    R08305cf8 r;
    r.a = *x;
    g08305cf8(x, x, -1);
    return r;
}
