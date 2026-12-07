/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile08781450[] __asm__("s_095ec690");
void *newObj08781450(int size) __asm__("FUN_0807e738");
int getA08781450(void) __asm__("FUN_0804d424");
int getB08781450(void) __asm__("FUN_09206f84");
int getC08781450(int a, int b) __asm__("FUN_08074ca0");
int useD08781450(int a) __asm__("FUN_08074ad4");
char *getE08781450(void) __asm__("FUN_08182a38");
char *lookF08781450(char *a, int b, int c) __asm__("FUN_0808dd9c");
void ctorG08781450(void *p, int a, int b, int c) __asm__("FUN_09207f44");
void regH08781450(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void initI08781450(void *p, int a) __asm__("FUN_08c6ecd0");

void *f08781450(int a, int b, int c) __asm__("FUN_08781450");
void *f08781450(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, sourceFile08781450);
    int x = getA08781450();
    unsigned char t = getC08781450(x, getB08781450());
    useD08781450(getB08781450());
    char *o = getE08781450();
    void *r = lookF08781450(o + 4, t, a);
    if (!r) {
        r = newObj08781450(0x4c6c);
        if (r)
            ctorG08781450(r, t, 0, b);
        regH08781450(o, t, r, a);
    } else
        initI08781450(r, b);
    return r;
}

int pred08781528(void) __asm__("FUN_08556770");
char *lookF208781528(char *a, int b) __asm__("FUN_0808e6f4");
void regH208781528(char *a, int b, void *c) __asm__("FUN_08067824");
void key08781528() __asm__("FUN_0808b008");

void *f08781528(int a, int b, int c) __asm__("FUN_08781528");
void *f08781528(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, sourceFile08781450);
    int x = getA08781450();
    unsigned char t = getC08781450(x, getB08781450());
    void *r;
    int none = !pred08781528();
    int zero = !a;
    if (none & zero) {
        r = f08781450((int)key08781528, b, c);
    } else {
        int key = (t << 8) | a;
        useD08781450(getB08781450());
        char *o = getE08781450();
        r = lookF208781528(o + 4, key);
        if (!r) {
            r = newObj08781450(0x4c6c);
            if (r)
                ctorG08781450(r, t, a, b);
            regH208781528(o, key, r);
        } else
            initI08781450(r, b);
    }
    return r;
}
