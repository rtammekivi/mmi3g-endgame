/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M080ef9a4C1EPcii=0x080f0be0 _ZN9M0832ec04C1EPcii=0x0832f7d8 _ZN9M08330534C1EPcii=0x08330dbc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M080ef9a4 {
    char m[100];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M080ef9a4(char *b, int kind, int a);
};
M080ef9a4 *f080ef9a4(int unused, char *ctx) __asm__("FUN_080ef9a4");
M080ef9a4 *f080ef9a4(int unused, char *ctx)
{
    return new M080ef9a4(ctx + 8, 514, *(int *)ctx);
}

struct M0832ec04 {
    char m[80];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M0832ec04(char *b, int kind, int a);
};
M0832ec04 *f0832ec04(int unused, char *ctx) __asm__("FUN_0832ec04");
M0832ec04 *f0832ec04(int unused, char *ctx)
{
    return new M0832ec04(ctx + 8, 514, *(int *)ctx);
}

struct M08330534 {
    char m[68];
    static void *operator new(unsigned) throw() __asm__("FUN_0807e738");
    M08330534(char *b, int kind, int a);
};
M08330534 *f08330534(int unused, char *ctx) __asm__("FUN_08330534");
M08330534 *f08330534(int unused, char *ctx)
{
    return new M08330534(ctx + 8, 514, *(int *)ctx);
}
