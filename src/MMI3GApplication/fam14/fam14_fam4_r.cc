/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R08305fe8C1Eii=0x08084d62 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R08305fe8 {
    int a[4];
    R08305fe8(int, int);
};
R08305fe8 f08305fe8() __asm__("FUN_08305fe8");
R08305fe8 f08305fe8()
{
    return R08305fe8(0, 5);
}
