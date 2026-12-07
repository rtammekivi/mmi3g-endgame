/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile08f83de0[] __asm__("s_09937814");
void *newObj(int size) __asm__("FUN_0807e738");
int getA(void) __asm__("FUN_0804d424");
int getB(void) __asm__("FUN_08ff94e2");
int getC(int a, int b) __asm__("FUN_08074ca0");
int useD(int a) __asm__("FUN_08074ad4");
char *getE(void) __asm__("FUN_08182a38");
char *lookF(char *a, int b, int c) __asm__("FUN_0808dd9c");
void ctorG(void *p, int a, int b, int c) __asm__("FUN_08ffb7f0");
void regH(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void initI(void *p, int a) __asm__("FUN_08c6ecd0");

void *f08f83de0(int a, int b, int c) __asm__("FUN_08f83de0");
void *f08f83de0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, sourceFile08f83de0);
    int x = getA();
    unsigned char t = getC(x, getB());
    useD(getB());
    char *o = getE();
    void *r = lookF(o + 4, t, a);
    if (!r) {
        r = newObj(0x4a5c);
        if (r)
            ctorG(r, t, 0, b);
        regH(o, t, r, a);
    } else
        initI(r, b);
    return r;
}
