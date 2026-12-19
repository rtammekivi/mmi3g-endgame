/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

unsigned sl08290d3c(const char *s) __asm__("FUN_0804cc08");
void as08290d3c(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl08290d3c[] __asm__("s_0945bf38");
int f08290d3c(const char *s, unsigned i) __asm__("FUN_08290d3c");
int f08290d3c(const char *s, unsigned i)
{
    if (i >= sl08290d3c(s))
        as08290d3c(0, fl08290d3c, 476);
    return (unsigned char)(s[i] - '0') <= 9;
}

unsigned sl082cea20(const char *s) __asm__("FUN_0804cc08");
void as082cea20(int c, const char *f, int l) __asm__("FUN_08e8ba78");
extern const char fl082cea20[] __asm__("s_09468fb8");
int f082cea20(const char *s, unsigned i) __asm__("FUN_082cea20");
int f082cea20(const char *s, unsigned i)
{
    if (i >= sl082cea20(s))
        as082cea20(0, fl082cea20, 476);
    return (unsigned char)(s[i] - '0') <= 9;
}
