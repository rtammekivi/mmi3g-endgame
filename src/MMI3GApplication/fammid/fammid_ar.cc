/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char s082a2dec[] __asm__("s_09460820");
extern const unsigned char t082a2dec[] __asm__("d_0945fc38");
int g082a2dec(int c, const char *s) __asm__("FUN_082a2d78");
int f082a2dec(int c) __asm__("FUN_082a2dec");
int f082a2dec(int c)
{
    if (!g082a2dec(c, s082a2dec))
        return 0;
    return (t082a2dec[c] >> 5) & 1;
}

extern const char s082a3938[] __asm__("s_09460c74");
extern const unsigned char t082a3938[] __asm__("d_0945fc38");
int g082a3938(int c, const char *s) __asm__("FUN_082a2d78");
int f082a3938(int c) __asm__("FUN_082a3938");
int f082a3938(int c)
{
    if (!g082a3938(c, s082a3938))
        return 0;
    return (t082a3938[c] >> 6) & 1;
}
