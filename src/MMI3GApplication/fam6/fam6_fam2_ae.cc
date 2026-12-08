/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file088cc9b0[] __asm__("s_096a2144");
void fwd088cc9b0(char *, int, int, int, int) __asm__("FUN_085f55ac");
void f088cc9b0(char *self, int a, int b, int c, int e) __asm__("FUN_088cc9b0");
void f088cc9b0(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(542, file088cc9b0);
    else
        fwd088cc9b0(p, a, b, c, e);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file088cc9e8[] __asm__("s_096a2144");
void fwd088cc9e8(char *, int, int, int, int) __asm__("FUN_085f55f8");
void f088cc9e8(char *self, int a, int b, int c, int e) __asm__("FUN_088cc9e8");
void f088cc9e8(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(553, file088cc9e8);
    else
        fwd088cc9e8(p, a, b, c, e);
}
