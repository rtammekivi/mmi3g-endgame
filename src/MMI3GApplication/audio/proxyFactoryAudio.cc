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

extern const char pfSrc_08388194[] __asm__("s_094e48a0");
int pfGetB_08388194(void) __asm__("FUN_0853ec06");
void pfCtor_08388194(void *p, int a, int b, int c) __asm__("FUN_0853ed5c");

void *pfGet_08388194(int a, int b, int c) __asm__("FUN_08388194");
void *pfGet_08388194(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_08388194);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08388194());
    pfUseD(pfGetB_08388194());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0xa4c);
        if (r)
            pfCtor_08388194(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

extern const char pfSrc2_0838826c[] __asm__("s_094e48a0");
void *pfCreate_0838826c(int a, int b, int c) __asm__("FUN_0838826c");
void *pfCreate_0838826c(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc2_0838826c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_08388194());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_08388194((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_08388194());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0xa4c);
            if (r)
                pfCtor_08388194(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

extern const char pfSrc_0836d708[] __asm__("s_0949716c");
int pfGetB_0836d708(void) __asm__("FUN_0837469e");
void pfCtor_0836d708(void *p, int a, int b, int c) __asm__("FUN_08375f08");

void *pfGet_0836d708(int a, int b, int c) __asm__("FUN_0836d708");
void *pfGet_0836d708(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_0836d708);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0836d708());
    pfUseD(pfGetB_0836d708());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x2c28);
        if (r)
            pfCtor_0836d708(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

extern const char pfSrc2_0836ffd0[] __asm__("s_09498658");
void *pfCreate_0836ffd0(int a, int b, int c) __asm__("FUN_0836ffd0");
void *pfCreate_0836ffd0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc2_0836ffd0);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_0836d708());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_0836d708((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_0836d708());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x2c28);
            if (r)
                pfCtor_0836d708(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

extern const char pfSrc_087ea284[] __asm__("s_09631f30");
int pfGetB_087ea284(void) __asm__("FUN_08fea1ac");
void pfCtor_087ea284(void *p, int a, int b, int c) __asm__("FUN_08fea230");

void *pfGet_087ea284(int a, int b, int c) __asm__("FUN_087ea284");
void *pfGet_087ea284(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_087ea284);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087ea284());
    pfUseD(pfGetB_087ea284());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x18b4);
        if (r)
            pfCtor_087ea284(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

extern const char pfSrc2_087ea35c[] __asm__("s_09631f30");
void *pfCreate_087ea35c(int a, int b, int c) __asm__("FUN_087ea35c");
void *pfCreate_087ea35c(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc2_087ea35c);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087ea284());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_087ea284((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_087ea284());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x18b4);
            if (r)
                pfCtor_087ea284(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}

extern const char pfSrc_087ea468[] __asm__("s_09631f30");
int pfGetB_087ea468(void) __asm__("FUN_091f3a3e");
void pfCtor_087ea468(void *p, int a, int b, int c) __asm__("FUN_091f4800");

void *pfGet_087ea468(int a, int b, int c) __asm__("FUN_087ea468");
void *pfGet_087ea468(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, pfSrc_087ea468);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087ea468());
    pfUseD(pfGetB_087ea468());
    char *o = pfGetE();
    void *r = pfLookF(o + 4, t, a);
    if (!r) {
        r = pfNewObj(0x8130);
        if (r)
            pfCtor_087ea468(r, t, 0, b);
        pfRegH(o, t, r, a);
    } else
        pfInitI(r, b);
    return r;
}

extern const char pfSrc2_087ea540[] __asm__("s_09631f30");
void *pfCreate_087ea540(int a, int b, int c) __asm__("FUN_087ea540");
void *pfCreate_087ea540(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, pfSrc2_087ea540);
    int x = pfGetA();
    unsigned char t = pfGetC(x, pfGetB_087ea468());
    void *r;
    int none = !pfPred();
    int zero = !a;
    if (none & zero) {
        r = pfGet_087ea468((int)pfKey, b, c);
    } else {
        int key = (t << 8) | a;
        pfUseD(pfGetB_087ea468());
        char *o = pfGetE();
        r = pfLookK(o + 4, key);
        if (!r) {
            r = pfNewObj(0x8130);
            if (r)
                pfCtor_087ea468(r, t, a, b);
            pfRegK(o, key, r);
        } else
            pfInitI(r, b);
    }
    return r;
}
