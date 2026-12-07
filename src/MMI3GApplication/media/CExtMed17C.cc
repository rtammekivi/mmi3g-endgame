/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile085d59a8[] __asm__("s_0958e188");
void *newObj085d59a8(int size) __asm__("FUN_0807e738");
int getA085d59a8(void) __asm__("FUN_0804d424");
int getB085d59a8(void) __asm__("FUN_0874ff2a");
int getC085d59a8(int a, int b) __asm__("FUN_08074ca0");
int useD085d59a8(int a) __asm__("FUN_08074ad4");
char *getE085d59a8(void) __asm__("FUN_08182a38");
char *lookF085d59a8(char *a, int b, int c) __asm__("FUN_0808dd9c");
void ctorG085d59a8(void *p, int a, int b, int c) __asm__("FUN_087515dc");
void regH085d59a8(char *a, int b, void *c, int d) __asm__("FUN_08066678");
void initI085d59a8(void *p, int a) __asm__("FUN_08c6ecd0");

void *f085d59a8(int a, int b, int c) __asm__("FUN_085d59a8");
void *f085d59a8(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x28a, sourceFile085d59a8);
    int x = getA085d59a8();
    unsigned char t = getC085d59a8(x, getB085d59a8());
    useD085d59a8(getB085d59a8());
    char *o = getE085d59a8();
    void *r = lookF085d59a8(o + 4, t, a);
    if (!r) {
        r = newObj085d59a8(0x2508);
        if (r)
            ctorG085d59a8(r, t, 0, b);
        regH085d59a8(o, t, r, a);
    } else
        initI085d59a8(r, b);
    return r;
}

int pred085d5a80(void) __asm__("FUN_08556770");
char *lookF2085d5a80(char *a, int b) __asm__("FUN_0808e6f4");
void regH2085d5a80(char *a, int b, void *c) __asm__("FUN_08067824");
void key085d5a80() __asm__("FUN_0808b008");

void *f085d5a80(int a, int b, int c) __asm__("FUN_085d5a80");
void *f085d5a80(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2a1, sourceFile085d59a8);
    int x = getA085d59a8();
    unsigned char t = getC085d59a8(x, getB085d59a8());
    void *r;
    int none = !pred085d5a80();
    int zero = !a;
    if (none & zero) {
        r = f085d59a8((int)key085d5a80, b, c);
    } else {
        int key = (t << 8) | a;
        useD085d59a8(getB085d59a8());
        char *o = getE085d59a8();
        r = lookF2085d5a80(o + 4, key);
        if (!r) {
            r = newObj085d59a8(0x2508);
            if (r)
                ctorG085d59a8(r, t, a, b);
            regH2085d5a80(o, key, r);
        } else
            initI085d59a8(r, b);
    }
    return r;
}
