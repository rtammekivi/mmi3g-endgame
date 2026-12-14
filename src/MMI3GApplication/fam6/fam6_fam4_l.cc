/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08879bdc[] __asm__("s_096808b0");
void g08879bdc(char *) __asm__("FUN_091cfd4c");
void f08879bdc(char *self) __asm__("FUN_08879bdc");
void f08879bdc(char *self)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(413, file08879bdc);
    else
        g08879bdc(p);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file0888caa4[] __asm__("s_09685e04");
void g0888caa4(char *) __asm__("FUN_0853fe3c");
void f0888caa4(char *self) __asm__("FUN_0888caa4");
void f0888caa4(char *self)
{
    char *p = *(char **)(self + 20);
    if (!p)
        hbAssertFailed(202, file0888caa4);
    else
        g0888caa4(p);
}
