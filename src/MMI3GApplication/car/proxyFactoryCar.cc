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

int pfGetB_0884d46c(void) __asm__("FUN_091e47a0");
void pfCtor_0884d46c(void *p, int a, int b, int c) __asm__("FUN_091e5314");

extern const char pfSrc_s_0966a378[] __asm__("s_0966a378");
void *pfGet_0884d46c(int a, int b, int c) __asm__("FUN_0884d46c");
void *pfGet_0884d46c(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0966a378);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0884d46c());
    pfUseD(pfGetB_0884d46c());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x9c88);
        if (r)
            pfCtor_0884d46c(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_0884d544(int a, int b, int c) __asm__("FUN_0884d544");
void *pfCreate_0884d544(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0966a378);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0884d46c());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_0884d46c((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_0884d46c());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x9c88);
            if (r)
                pfCtor_0884d46c(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_08874230(void) __asm__("FUN_091f7a9e");
void pfCtor_08874230(void *p, int a, int b, int c) __asm__("FUN_091f7d60");

extern const char pfSrc_s_0967c7b8[] __asm__("s_0967c7b8");
void *pfGet_08874230(int a, int b, int c) __asm__("FUN_08874230");
void *pfGet_08874230(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0967c7b8);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08874230());
    pfUseD(pfGetB_08874230());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x1704);
        if (r)
            pfCtor_08874230(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_08874308(int a, int b, int c) __asm__("FUN_08874308");
void *pfCreate_08874308(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0967c7b8);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08874230());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_08874230((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_08874230());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x1704);
            if (r)
                pfCtor_08874230(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
