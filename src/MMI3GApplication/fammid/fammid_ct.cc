/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g08281800(char *p, int n) __asm__("FUN_08277f3c");
int cnt08281800(char *p) __asm__("FUN_082815b0");
char *f08281800(char *p, int n) __asm__("FUN_08281800");
char *f08281800(char *p, int n)
{
    char *b = 0;
    char *r = 0;
    if (p)
        b = p + g08281800(p + 24, 4);
    int c = (b != 0) & (n > 0);
    if (c) {
        if (n < cnt08281800(p))
            r = b + n * 10;
    }
    return r;
}

int g08285fe8(char *p, int n) __asm__("FUN_08277f3c");
int cnt08285fe8(char *p) __asm__("FUN_08285d9c");
char *f08285fe8(char *p, int n) __asm__("FUN_08285fe8");
char *f08285fe8(char *p, int n)
{
    char *b = 0;
    char *r = 0;
    if (p)
        b = p + g08285fe8(p + 24, 4);
    int c = (b != 0) & (n > 0);
    if (c) {
        if (n < cnt08285fe8(p))
            r = b + n * 6;
    }
    return r;
}
