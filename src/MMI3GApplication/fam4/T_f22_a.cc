/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M086bf84cC1EPcii=0x086c0278 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M086bf84c {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M086bf84c(char *b, int kind, int a);
};
M086bf84c *f086bf84c(int unused, char *ctx) __asm__("FUN_086bf84c");
M086bf84c *f086bf84c(int unused, char *ctx)
{
    return new M086bf84c(ctx + 8, 514, *(int *)ctx);
}
