/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9R0873bff8C1EPKv=0x0873bfe4 _ZN9R0874af58C1EPKv=0x08085a24 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R0873bff8 {
    R0873bff8(const void *);
    ~R0873bff8();
    int m_;
};
R0873bff8 f0873bff8(char *self) __asm__("FUN_0873bff8");
R0873bff8 f0873bff8(char *self)
{
    return R0873bff8(self + 68);
}

struct R0874af58 {
    R0874af58(const void *);
    ~R0874af58();
    int m_;
};
R0874af58 f0874af58(char *self) __asm__("FUN_0874af58");
R0874af58 f0874af58(char *self)
{
    return R0874af58(self + 8);
}
