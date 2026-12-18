/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R0903111cC1Eii=0x08084d62 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R0903111c {
    int a[4];
    R0903111c(int, int);
};
R0903111c f0903111c() __asm__("FUN_0903111c");
R0903111c f0903111c()
{
    return R0903111c(0, 1);
}
