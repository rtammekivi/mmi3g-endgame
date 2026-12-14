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

int pfGetB_08348598(void) __asm__("FUN_084ec82c");
void pfCtor_08348598(void *p, int a, int b, int c) __asm__("FUN_084f3d78");

extern const char pfSrc_s_0948f2b4[] __asm__("s_0948f2b4");
void *pfGet_08348598(int a, int b, int c) __asm__("FUN_08348598");
void *pfGet_08348598(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0948f2b4);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08348598());
    pfUseD(pfGetB_08348598());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0xa230);
        if (r)
            pfCtor_08348598(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_08348670(int a, int b, int c) __asm__("FUN_08348670");
void *pfCreate_08348670(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0948f2b4);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08348598());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_08348598((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_08348598());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xa230);
            if (r)
                pfCtor_08348598(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_087e0cd0(void) __asm__("FUN_0920f5fc");
void pfCtor_087e0cd0(void *p, int a, int b, int c) __asm__("FUN_0921041c");

extern const char pfSrc_s_0962c51c[] __asm__("s_0962c51c");
void *pfGet_087e0cd0(int a, int b, int c) __asm__("FUN_087e0cd0");
void *pfGet_087e0cd0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0962c51c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087e0cd0());
    pfUseD(pfGetB_087e0cd0());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0xc8c);
        if (r)
            pfCtor_087e0cd0(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_087e0da8(int a, int b, int c) __asm__("FUN_087e0da8");
void *pfCreate_087e0da8(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0962c51c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087e0cd0());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_087e0cd0((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_087e0cd0());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xc8c);
            if (r)
                pfCtor_087e0cd0(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_088b43f0(void) __asm__("FUN_091fd0da");
void pfCtor_088b43f0(void *p, int a, int b, int c) __asm__("FUN_09201720");

extern const char pfSrc_s_096946c0[] __asm__("s_096946c0");
void *pfGet_088b43f0(int a, int b, int c) __asm__("FUN_088b43f0");
void *pfGet_088b43f0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_096946c0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_088b43f0());
    pfUseD(pfGetB_088b43f0());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x3f78);
        if (r)
            pfCtor_088b43f0(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_088b44c8(int a, int b, int c) __asm__("FUN_088b44c8");
void *pfCreate_088b44c8(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_096946c0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_088b43f0());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_088b43f0((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_088b43f0());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x3f78);
            if (r)
                pfCtor_088b43f0(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_08959c98(void) __asm__("FUN_0920a65a");
void pfCtor_08959c98(void *p, int a, int b, int c) __asm__("FUN_0920ba08");

extern const char pfSrc_s_096e8be0[] __asm__("s_096e8be0");
void *pfGet_08959c98(int a, int b, int c) __asm__("FUN_08959c98");
void *pfGet_08959c98(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_096e8be0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08959c98());
    pfUseD(pfGetB_08959c98());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x1dec);
        if (r)
            pfCtor_08959c98(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_08959d70(int a, int b, int c) __asm__("FUN_08959d70");
void *pfCreate_08959d70(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_096e8be0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08959c98());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_08959c98((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_08959c98());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x1dec);
            if (r)
                pfCtor_08959c98(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_089a57f8(void) __asm__("FUN_0920cdd6");
void pfCtor_089a57f8(void *p, int a, int b, int c) __asm__("FUN_0920e758");

extern const char pfSrc_s_0970ed10[] __asm__("s_0970ed10");
void *pfGet_089a57f8(int a, int b, int c) __asm__("FUN_089a57f8");
void *pfGet_089a57f8(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0970ed10);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_089a57f8());
    pfUseD(pfGetB_089a57f8());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x11e8);
        if (r)
            pfCtor_089a57f8(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_089a58d0(int a, int b, int c) __asm__("FUN_089a58d0");
void *pfCreate_089a58d0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0970ed10);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_089a57f8());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_089a57f8((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_089a57f8());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x11e8);
            if (r)
                pfCtor_089a57f8(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_081b0e90(void) __asm__("FUN_081b8fe4");
void pfCtor_081b0e90(void *p, int a, int b, int c) __asm__("FUN_081ba3ec");

extern const char pfSrc_s_094093a8[] __asm__("s_094093a8");
void *pfGet_081b0e90(int a, int b, int c) __asm__("FUN_081b0e90");
void *pfGet_081b0e90(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_094093a8);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_081b0e90());
    pfUseD(pfGetB_081b0e90());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0xdb0);
        if (r)
            pfCtor_081b0e90(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_081b1050(int a, int b, int c) __asm__("FUN_081b1050");
void *pfCreate_081b1050(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_094093a8);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_081b0e90());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_081b0e90((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_081b0e90());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xdb0);
            if (r)
                pfCtor_081b0e90(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

void *pfCreateT_081b0f68(int t, int a, int b, int c) __asm__("FUN_081b0f68");
void *pfCreateT_081b0f68(int t, int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2c9, pfSrc_s_094093a8);
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_081b0e90((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(t);
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xdb0);
            if (r)
                pfCtor_081b0e90(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

int pfGetB_081b6c50(void) __asm__("FUN_081facf2");
void pfCtor_081b6c50(void *p, int a, int b, int c) __asm__("FUN_081fb23c");

extern const char pfSrc_s_0940a32c[] __asm__("s_0940a32c");
void *pfGet_081b6c50(int a, int b, int c) __asm__("FUN_081b6c50");
void *pfGet_081b6c50(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_s_0940a32c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_081b6c50());
    pfUseD(pfGetB_081b6c50());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x1f70);
        if (r)
            pfCtor_081b6c50(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

void *pfCreate_081b6e10(int a, int b, int c) __asm__("FUN_081b6e10");
void *pfCreate_081b6e10(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc_s_0940a32c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_081b6c50());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_081b6c50((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_081b6c50());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x1f70);
            if (r)
                pfCtor_081b6c50(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

void *pfCreateT_081b6d28(int t, int a, int b, int c) __asm__("FUN_081b6d28");
void *pfCreateT_081b6d28(int t, int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2c9, pfSrc_s_0940a32c);
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_081b6c50((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(t);
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x1f70);
            if (r)
                pfCtor_081b6c50(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
