/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

unsigned sl08294e94(const char *s) __asm__("FUN_0804cc08");
void as08294e94(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl08294e94[] __asm__("s_0945c310");
char *sc08294e94(char *d, const char *s) __asm__("FUN_0804a8ec");
char *f08294e94(char *d, const char *s) __asm__("FUN_08294e94");
char *f08294e94(char *d, const char *s)
{
    if (s) {
        if (sl08294e94(s) + sl08294e94(d) > 223)
            as08294e94(0, fl08294e94, 388);
        if (sl08294e94(s) + sl08294e94(d) <= 223)
            sc08294e94(d, s);
    }
    return d;
}

unsigned sl082cde98(const char *s) __asm__("FUN_0804cc08");
void as082cde98(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl082cde98[] __asm__("s_09468b4c");
char *sc082cde98(char *d, const char *s) __asm__("FUN_0804a8ec");
char *f082cde98(char *d, const char *s) __asm__("FUN_082cde98");
char *f082cde98(char *d, const char *s)
{
    if (s) {
        if (sl082cde98(s) + sl082cde98(d) > 511)
            as082cde98(0, fl082cde98, 388);
        if (sl082cde98(s) + sl082cde98(d) <= 511)
            sc082cde98(d, s);
    }
    return d;
}

unsigned sl082cfe48(const char *s) __asm__("FUN_0804cc08");
void as082cfe48(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl082cfe48[] __asm__("s_09469b60");
char *sc082cfe48(char *d, const char *s) __asm__("FUN_0804a8ec");
char *f082cfe48(char *d, const char *s) __asm__("FUN_082cfe48");
char *f082cfe48(char *d, const char *s)
{
    if (s) {
        if (sl082cfe48(s) + sl082cfe48(d) > 149)
            as082cfe48(0, fl082cfe48, 388);
        if (sl082cfe48(s) + sl082cfe48(d) <= 149)
            sc082cfe48(d, s);
    }
    return d;
}
