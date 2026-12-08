/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416d74[] __asm__("s_0950bb94");
void f08416d74(char *self) __asm__("FUN_08416d74");
void f08416d74(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(128, file08416d74);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 3);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 40))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416dc0[] __asm__("s_0950bb94");
void f08416dc0(char *self) __asm__("FUN_08416dc0");
void f08416dc0(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(137, file08416dc0);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 2);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 44))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416e0c[] __asm__("s_0950bb94");
void f08416e0c(char *self) __asm__("FUN_08416e0c");
void f08416e0c(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(146, file08416e0c);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 3);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 48))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416e58[] __asm__("s_0950bb94");
void f08416e58(char *self) __asm__("FUN_08416e58");
void f08416e58(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(155, file08416e58);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 3);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 52))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416ea4[] __asm__("s_0950bb94");
void f08416ea4(char *self) __asm__("FUN_08416ea4");
void f08416ea4(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(164, file08416ea4);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 4);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 56))(b);
    }
}
