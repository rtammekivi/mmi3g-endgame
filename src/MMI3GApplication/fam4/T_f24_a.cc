/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M086bede4C1ERKiij=0x0860909c _ZN9M086c175cC1ERKiij=0x086c4148 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M086bede4 {
    char m[196];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086bede4(const int &a, int kind, unsigned id);
};
M086bede4 *f086bede4(int unused, char *ctx) __asm__("FUN_086bede4");
M086bede4 *f086bede4(int unused, char *ctx)
{
    return new M086bede4(*(int *)(ctx + 8), 514, *(unsigned *)ctx);
}

struct M086c175c {
    char m[276];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086c175c(const int &a, int kind, unsigned id);
};
M086c175c *f086c175c(int unused, char *ctx) __asm__("FUN_086c175c");
M086c175c *f086c175c(int unused, char *ctx)
{
    return new M086c175c(*(int *)(ctx + 8), 514, *(unsigned *)ctx);
}
