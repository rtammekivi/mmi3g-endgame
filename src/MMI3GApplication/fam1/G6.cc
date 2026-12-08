/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416bdc[] __asm__("s_0950bb94");
void f08416bdc(char *self) __asm__("FUN_08416bdc");
void f08416bdc(char *self)
{
    char *p = *(char **)(self + 12);
    if (!p)
        hbAssertFailed(76, file08416bdc);
    else
        (*(void (**)(char *))(*(char **)p + 16))(p);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416c10[] __asm__("s_0950bb94");
void f08416c10(char *self) __asm__("FUN_08416c10");
void f08416c10(char *self)
{
    char *p = *(char **)(self + 12);
    if (!p)
        hbAssertFailed(84, file08416c10);
    else
        (*(void (**)(char *))(*(char **)p + 20))(p);
}
