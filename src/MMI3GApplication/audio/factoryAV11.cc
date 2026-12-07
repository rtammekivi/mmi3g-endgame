/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M09062458C1ERKiij=0x09066fc0 _ZN9M0906a594C1ERKiij=0x0906c2ac _ZN9M0906e670C1ERKiij=0x0906f884 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M09062458 {
    char m[640];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M09062458(const int &a, int kind, unsigned id);
};
M09062458 *f09062458(int unused, char *ctx) __asm__("FUN_09062458");
M09062458 *f09062458(int unused, char *ctx)
{
    return new M09062458(*(int *)(ctx + 8), 514, *(unsigned *)ctx);
}

struct M0906a594 {
    char m[316];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0906a594(const int &a, int kind, unsigned id);
};
M0906a594 *f0906a594(int unused, char *ctx) __asm__("FUN_0906a594");
M0906a594 *f0906a594(int unused, char *ctx)
{
    return new M0906a594(*(int *)(ctx + 8), 514, *(unsigned *)ctx);
}

struct M0906e670 {
    char m[632];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0906e670(const int &a, int kind, unsigned id);
};
M0906e670 *f0906e670(int unused, char *ctx) __asm__("FUN_0906e670");
M0906e670 *f0906e670(int unused, char *ctx)
{
    return new M0906e670(*(int *)(ctx + 8), 514, *(unsigned *)ctx);
}
