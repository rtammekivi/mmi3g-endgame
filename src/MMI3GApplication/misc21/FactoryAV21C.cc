/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile089b8e70[] __asm__("d_09719744");
void *newObj(int size) __asm__("FUN_0807e738");
int getA(void) __asm__("FUN_0804d424");
int getB(void) __asm__("FUN_0904fcac");
int getC(int a, int b) __asm__("FUN_08074ca0");
int useD(int a) __asm__("FUN_08074ad4");
int getF(void) __asm__("FUN_08556770");
char *getE(void) __asm__("FUN_08182a38");
char *lookF(char *a, int b) __asm__("FUN_0808e6f4");
void *byOther(int a, int b, int c) __asm__("FUN_089b8d98");
void ctorG(void *p, int a, int b, int c) __asm__("FUN_09050120");
void regH(char *a, int b, void *c) __asm__("FUN_08067824");
void initI(void *p, int a) __asm__("FUN_08c6ecd0");

void *f089b8e70(int a, int b, int c) __asm__("FUN_089b8e70");
void *f089b8e70(int a, int b, int c)
{
    void *r;
    if (c)
        hbAssertFailed(0x2a1, sourceFile089b8e70);
    int x = getA();
    unsigned char t = getC(x, getB());
    if ((int)(getF() == 0) & (int)(a == 0))
        r = byOther(0x808b008, b, c);
    else {
        useD(getB());
        int key = (t << 8) | a;
        char *o = getE();
        r = lookF(o + 4, key);
        if (!r) {
            r = newObj(0x22a4);
            if (r)
                ctorG(r, t, a, b);
            regH(o, key, r);
        } else
            initI(r, b);
    }
    return r;
}
