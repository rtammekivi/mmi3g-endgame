/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9R085e3b74C1Eii=0x08084d62 _ZN9R085fabc4C1Eii=0x08084d62 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R085e3b74 {
    int a[4];
    R085e3b74(int, int);
};
R085e3b74 f085e3b74() __asm__("FUN_085e3b74");
R085e3b74 f085e3b74()
{
    return R085e3b74(2, 0);
}

struct R085fabc4 {
    int a[4];
    R085fabc4(int, int);
};
R085fabc4 f085fabc4() __asm__("FUN_085fabc4");
R085fabc4 f085fabc4()
{
    return R085fabc4(1, 1);
}
