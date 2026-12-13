/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_09698fcc");
void *newObj(int size) __asm__("FUN_0807e738");
int getA(void) __asm__("FUN_0804d424");
int getB(void) __asm__("FUN_09203f86");
int getC(int a, int b) __asm__("FUN_08074ca0");
int useD(int a) __asm__("FUN_08074ad4");
int getF(void) __asm__("FUN_08556770");
char *getE(void) __asm__("FUN_08182a38");
char *lookF(char *a, int b, int c) __asm__("FUN_0808dd9c");
char *lookK(char *a, int b) __asm__("FUN_0808e6f4");
void ctorG(void *p, int a, int b, int c) __asm__("FUN_092042fc");
void regH(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void regK(char *a, int b, void *c) __asm__("FUN_08067824");
void initI(void *p, int a) __asm__("FUN_08c6ecd0");

void *ddProxyCreate(int a, int b, int c) __asm__("FUN_088bef88");
void *ddProxyCreate(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, sourceFile);
    int x = getA();
    unsigned char t = getC(x, getB());
    useD(getB());
    char *o = getE();
    void *r = lookF(o + 4, t, a);
    if (!r) {
        r = newObj(0x1bcc);
        if (r)
            ctorG(r, t, 0, b);
        regH(o, t, r, a);
    } else
        initI(r, b);
    return r;
}

void *ddProxyGet(int a, int b, int c) __asm__("FUN_088bf060");
void *ddProxyGet(int a, int b, int c)
{
    void *r;
    if (c)
        hbAssertFailed(0x2a1, sourceFile);
    int x = getA();
    unsigned char t = getC(x, getB());
    if ((int)(getF() == 0) & (int)(a == 0))
        r = ddProxyCreate(0x808b008, b, c);
    else {
        useD(getB());
        int key = (t << 8) | a;
        char *o = getE();
        r = lookK(o + 4, key);
        if (!r) {
            r = newObj(0x1bcc);
            if (r)
                ctorG(r, t, a, b);
            regK(o, key, r);
        } else
            initI(r, b);
    }
    return r;
}
