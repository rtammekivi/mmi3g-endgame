/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9T0821119cC1EPci=0x08211180 _ZN9T082111c4C1EPci=0x08211180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct T0821119c {
    T0821119c(char *p, int k);
    ~T0821119c();
    int m[2];
};
T0821119c f0821119c(char *p) __asm__("FUN_0821119c");
T0821119c f0821119c(char *p)
{
    return T0821119c(p + 4, 1);
}

struct T082111c4 {
    T082111c4(char *p, int k);
    ~T082111c4();
    int m[2];
};
T082111c4 f082111c4(char *p) __asm__("FUN_082111c4");
T082111c4 f082111c4(char *p)
{
    return T082111c4(p + 4, 0);
}
