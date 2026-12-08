/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file084178b4[] __asm__("s_0950bb94");
void f084178b4(char *self) __asm__("FUN_084178b4");
void f084178b4(char *self)
{
    char *p = *(char **)(self + 16);
    if (!p)
        hbAssertFailed(563, file084178b4);
    else
        (*(void (**)(char *))(*(char **)p + 216))(p);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file084178ec[] __asm__("s_0950bb94");
void f084178ec(char *self) __asm__("FUN_084178ec");
void f084178ec(char *self)
{
    char *p = *(char **)(self + 16);
    if (!p)
        hbAssertFailed(572, file084178ec);
    else
        (*(void (**)(char *))(*(char **)p + 220))(p);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08417924[] __asm__("s_0950bb94");
void f08417924(char *self) __asm__("FUN_08417924");
void f08417924(char *self)
{
    char *p = *(char **)(self + 16);
    if (!p)
        hbAssertFailed(581, file08417924);
    else
        (*(void (**)(char *))(*(char **)p + 224))(p);
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file0841795c[] __asm__("s_0950bb94");
void f0841795c(char *self) __asm__("FUN_0841795c");
void f0841795c(char *self)
{
    char *p = *(char **)(self + 16);
    if (!p)
        hbAssertFailed(590, file0841795c);
    else
        (*(void (**)(char *))(*(char **)p + 228))(p);
}
