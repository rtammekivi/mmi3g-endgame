/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416b44[] __asm__("s_0950bb94");
void f08416b44(char *self) __asm__("FUN_08416b44");
void f08416b44(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(58, file08416b44);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 1);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 8))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416b90[] __asm__("s_0950bb94");
void f08416b90(char *self) __asm__("FUN_08416b90");
void f08416b90(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(67, file08416b90);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 0);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 12))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416c44[] __asm__("s_0950bb94");
void f08416c44(char *self) __asm__("FUN_08416c44");
void f08416c44(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(92, file08416c44);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 2);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 24))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416c90[] __asm__("s_0950bb94");
void f08416c90(char *self) __asm__("FUN_08416c90");
void f08416c90(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(101, file08416c90);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 1);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 28))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416cdc[] __asm__("s_0950bb94");
void f08416cdc(char *self) __asm__("FUN_08416cdc");
void f08416cdc(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(110, file08416cdc);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 2);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 32))(b);
    }
}

void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char file08416d28[] __asm__("s_0950bb94");
void f08416d28(char *self) __asm__("FUN_08416d28");
void f08416d28(char *self)
{
    char *a = *(char **)(self + 8);
    if (!a || !*(char **)(self + 12))
        hbAssertFailed(119, file08416d28);
    else {
        (*(void (**)(char *, int))(*(char **)a + 8))(a, 2);
        char *b = *(char **)(self + 12);
        (*(void (**)(char *))(*(char **)b + 36))(b);
    }
}
