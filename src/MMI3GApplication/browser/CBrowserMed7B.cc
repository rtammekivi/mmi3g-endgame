/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileBrowser7[] __asm__("s_094ec4c0");

struct BrowserProxy7 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(void *self, int a, int b, int c, int d);
};

void fwd083abc44(void *self, BrowserProxy7 **p, int a, int b, int c, int d) __asm__("FUN_083abc44");

void fwd083abc44(void *self, BrowserProxy7 **p, int a, int b, int c, int d)
{
    if (p == 0)
        hbAssertFailed(60, fileBrowser7);
    else
        (*p)->v10(self, a, b, c, d);
}
