/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R086744d0C1EPKv=0x08609b84 _ZN9R086744f4C1EPKv=0x08609b84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R086744d0 {
    R086744d0(const void *);
    ~R086744d0();
    int m_;
};
R086744d0 f086744d0(char *self) __asm__("FUN_086744d0");
R086744d0 f086744d0(char *self)
{
    return R086744d0(self + 36);
}

struct R086744f4 {
    R086744f4(const void *);
    ~R086744f4();
    int m_;
};
R086744f4 f086744f4(char *self) __asm__("FUN_086744f4");
R086744f4 f086744f4(char *self)
{
    return R086744f4(self + 48);
}
