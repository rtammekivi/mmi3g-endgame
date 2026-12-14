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

int pfGetB_084dfe3c(void) __asm__("FUN_08754f58");
void pfCtor_084dfe3c(void *p, int a, int b, int c) __asm__("FUN_087553e0");

extern const char pfSrc_s_09541020[] __asm__("s_09541020");
void *pfGet_084dfe3c(int a, int b, int c) __asm__("FUN_084dfe3c");
void *pfGet_084dfe3c(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_09541020);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_084dfe3c());
    pfUseD(pfGetB_084dfe3c());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x2618);
        if (r)
            pfCtor_084dfe3c(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_084dff14(int a, int b, int c) __asm__("FUN_084dff14");
void *pfCreate_084dff14(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_09541020);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_084dfe3c());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_084dfe3c((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_084dfe3c());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x2618);
            if (r)
                pfCtor_084dfe3c(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_086cfe1c(void) __asm__("FUN_087665f8");
void pfCtor_086cfe1c(void *p, int a, int b, int c) __asm__("FUN_08766a80");

extern const char pfSrc_s_095c9464[] __asm__("s_095c9464");
void *pfGet_086cfe1c(int a, int b, int c) __asm__("FUN_086cfe1c");
void *pfGet_086cfe1c(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_095c9464);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_086cfe1c());
    pfUseD(pfGetB_086cfe1c());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x2b00);
        if (r)
            pfCtor_086cfe1c(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_086cfef4(int a, int b, int c) __asm__("FUN_086cfef4");
void *pfCreate_086cfef4(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_095c9464);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_086cfe1c());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_086cfe1c((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_086cfe1c());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x2b00);
            if (r)
                pfCtor_086cfe1c(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
