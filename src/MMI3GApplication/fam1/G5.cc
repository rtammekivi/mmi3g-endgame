/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08417c1c[] __asm__("s_0950bb94");
void f08417c1c(char *self, unsigned short *a) __asm__("FUN_08417c1c");
void f08417c1c(char *self, unsigned short *a)
{
    char *p = *(char **)(self + 16);
    if (!p)
        hbAssertFailed(697, file08417c1c);
    else
        (*(void (**)(char *, int))(*(char **)p + 48))(p, *a);
}
