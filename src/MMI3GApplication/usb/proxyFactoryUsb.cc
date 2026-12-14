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

int pfGetB_089c73b0(void) __asm__("FUN_090046ea");
void pfCtor_089c73b0(void *p, int a, int b, int c) __asm__("FUN_090047d8");
void *pfGet_089c72d8(int a, int b, int c) __asm__("FUN_089c72d8");

extern const char pfSrc_s_0971d3e8[] __asm__("s_0971d3e8");
void *pfCreate_089c73b0(int a, int b, int c) __asm__("FUN_089c73b0");
void *pfCreate_089c73b0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0971d3e8);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_089c73b0());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_089c72d8((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_089c73b0());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x600);
            if (r)
                pfCtor_089c73b0(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_089c7c24(void) __asm__("FUN_089f03f8");
void pfCtor_089c7c24(void *p, int a, int b, int c) __asm__("FUN_089f04bc");
void *pfGet_089c7b4c(int a, int b, int c) __asm__("FUN_089c7b4c");

extern const char pfSrc_s_0971d614[] __asm__("s_0971d614");
void *pfCreate_089c7c24(int a, int b, int c) __asm__("FUN_089c7c24");
void *pfCreate_089c7c24(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0971d614);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_089c7c24());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_089c7b4c((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_089c7c24());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x1ac8);
            if (r)
                pfCtor_089c7c24(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
