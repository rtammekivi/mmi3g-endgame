/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *, int) __asm__("FUN_08084cfc");
extern const char file0841704c[] __asm__("s_0950bb94");
void f0841704c(char *self, int a) __asm__("FUN_0841704c");
void f0841704c(char *self, int a)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(223, file0841704c, a);
    else
        (*(void (**)(char *, int))(*(char **)p + 8))(p, *(int *)(self + 4));
}

void hbAssertFailed(int, const char *, int) __asm__("FUN_08084cfc");
extern const char file0841756c[] __asm__("s_0950bb94");
void f0841756c(char *self, int a) __asm__("FUN_0841756c");
void f0841756c(char *self, int a)
{
    char *p = *(char **)(self + 8);
    if (!p)
        hbAssertFailed(432, file0841756c, a);
    else
        (*(void (**)(char *, int))(*(char **)p + 12))(p, *(int *)(self + 4));
}
