/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile0843e5b0[] __asm__("d_09519ca4");
void *newObj(int size) __asm__("FUN_0807e738");
char *getE(void) __asm__("FUN_08182a38");
void ctorO(void *p, int a, int b) __asm__("FUN_0843f488");
void regH(char *a, int b, void *c) __asm__("FUN_08066e68");

void *f0843e5b0(int a, int b, int c) __asm__("FUN_0843e5b0");
void *f0843e5b0(int a, int b, int c)
{
    if (c)
        hbAssertFailed(0x2eb, sourceFile0843e5b0);
    char *o = getE();
    void *r = newObj(0x6b4);
    if (r)
        ctorO(r, a, b);
    regH(o, a, r);
    return r;
}
