/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *sncpy0829da40(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
struct E0829da40 {
    char s[12];
};
struct X0829da40 {
    char h[4];
    E0829da40 e[16];
};
X0829da40 *f0829da40(X0829da40 *d, const X0829da40 *s) __asm__("FUN_0829da40");
X0829da40 *f0829da40(X0829da40 *d, const X0829da40 *s)
{
    if (d != s) {
        for (unsigned i = 0; i < 16; i++)
            sncpy0829da40(d->e[i].s, s->e[i].s, 9);
    }
    return d;
}

char *sncpy082e8894(char *d, const char *s, unsigned n) __asm__("FUN_08049910");
struct E082e8894 {
    char s[8];
};
struct X082e8894 {
    char h[4];
    E082e8894 e[16];
};
X082e8894 *f082e8894(X082e8894 *d, const X082e8894 *s) __asm__("FUN_082e8894");
X082e8894 *f082e8894(X082e8894 *d, const X082e8894 *s)
{
    if (d != s) {
        for (unsigned i = 0; i < 16; i++)
            sncpy082e8894(d->e[i].s, s->e[i].s, 6);
    }
    return d;
}
