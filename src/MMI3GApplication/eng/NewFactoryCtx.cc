/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M08537710C1EPcii=0x08538aec _ZN9M0853f03cC1EPcii=0x0853f358 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M08537710 {
    char m[84];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08537710(char *b, int kind, int a);
};
M08537710 *f08537710(int unused, char *ctx) __asm__("FUN_08537710");
M08537710 *f08537710(int unused, char *ctx)
{
    return new M08537710(ctx + 8, 514, *(int *)ctx);
}

struct M0853f03c {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0853f03c(char *b, int kind, int a);
};
M0853f03c *f0853f03c(int unused, char *ctx) __asm__("FUN_0853f03c");
M0853f03c *f0853f03c(int unused, char *ctx)
{
    return new M0853f03c(ctx + 8, 514, *(int *)ctx);
}
