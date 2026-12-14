/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *pfNewObj(int size) __asm__("FUN_0807e738");
int pfGetA(void) __asm__("FUN_0804d424");
int pfGetC(int a, int b) __asm__("FUN_08074ca0");
int pfUseD(int a) __asm__("FUN_08074ad4");
char *pfGetE(void) __asm__("FUN_08182a38");
char *pfLookF(char *a, int b, int c) __asm__("FUN_0808dd9c");
char *pfLookK(char *a, int b) __asm__("FUN_0808e6f4");
void pfRegH(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void pfRegK(char *a, int b, void *c) __asm__("FUN_08067824");
void pfInitI(void *p, int a) __asm__("FUN_08c6ecd0");
int pfPred(void) __asm__("FUN_08556770");
void pfKey() __asm__("FUN_0808b008");

int pfGetB_0840cdc8(void) __asm__("FUN_0850a1cc");
void pfCtor_0840cdc8(void *p, int a, int b, int c) __asm__("FUN_08511dd8");

extern const char pfSrc_s_09507fe0[] __asm__("s_09507fe0");
void *pfGet_0840cdc8(int a, int b, int c) __asm__("FUN_0840cdc8");
void *pfGet_0840cdc8(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_09507fe0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0840cdc8());
    pfUseD(pfGetB_0840cdc8());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0xd350);
        if (r)
            pfCtor_0840cdc8(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_0840cea0(int a, int b, int c) __asm__("FUN_0840cea0");
void *pfCreate_0840cea0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_09507fe0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0840cdc8());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_0840cdc8((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_0840cdc8());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xd350);
            if (r)
                pfCtor_0840cdc8(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
