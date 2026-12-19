/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

unsigned sl0828a630(const char *s) __asm__("FUN_0804cc08");
void as0828a630(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl0828a630[] __asm__("s_0945baa4");
char *sc0828a630(char *d, const char *s) __asm__("FUN_08048cd0");
char *f0828a630(char *d, const char *s) __asm__("FUN_0828a630");
char *f0828a630(char *d, const char *s)
{
    if (sl0828a630(s) > 223)
        as0828a630(0, fl0828a630, 464);
    if (sl0828a630(s) <= 223)
        sc0828a630(d, s);
    return d;
}

unsigned sl082ccd78(const char *s) __asm__("FUN_0804cc08");
void as082ccd78(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl082ccd78[] __asm__("s_09468b4c");
char *sc082ccd78(char *d, const char *s) __asm__("FUN_08048cd0");
char *f082ccd78(char *d, const char *s) __asm__("FUN_082ccd78");
char *f082ccd78(char *d, const char *s)
{
    if (sl082ccd78(s) > 149)
        as082ccd78(0, fl082ccd78, 464);
    if (sl082ccd78(s) <= 149)
        sc082ccd78(d, s);
    return d;
}

unsigned sl082cd150(const char *s) __asm__("FUN_0804cc08");
void as082cd150(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl082cd150[] __asm__("s_09468b4c");
char *sc082cd150(char *d, const char *s) __asm__("FUN_08048cd0");
char *f082cd150(char *d, const char *s) __asm__("FUN_082cd150");
char *f082cd150(char *d, const char *s)
{
    if (sl082cd150(s) > 511)
        as082cd150(0, fl082cd150, 464);
    if (sl082cd150(s) <= 511)
        sc082cd150(d, s);
    return d;
}
