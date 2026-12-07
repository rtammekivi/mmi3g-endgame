/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9656540[] __asm__("d_09656540");
extern char vt96f2520[] __asm__("d_096f2520");
void sub4bc(void *p) __asm__("FUN_0881a4bc");
void sub8f0(void *p) __asm__("FUN_0881a8f0");
void sub4bc2(void *p) __asm__("FUN_089764bc");
void sub6b8(void *p) __asm__("FUN_089766b8");
void timerDtor(void *p) __asm__("FUN_08094ab4");
void baseDtor(void *p) __asm__("FUN_080857fc");
void operatorDelete(void *p) __asm__("FUN_0807e414");
void d0881a91c(char *a) __asm__("FUN_0881a91c");
void d089766e4(char *a) __asm__("FUN_089766e4");

void d0881a91c(char *a)
{
    char *sub = a + 16;
    *(char **)a = vt9656540;
    *(char **)(a + 16) = vt9656540 + 24;
    sub4bc(sub);
    timerDtor(a + 0xc0);
    timerDtor(a + 0xac);
    sub8f0(sub);
    baseDtor(a);
    operatorDelete(a);
}

void d089766e4(char *a)
{
    char *sub = a + 16;
    *(char **)a = vt96f2520;
    *(char **)(a + 16) = vt96f2520 + 24;
    sub4bc2(sub);
    timerDtor(a + 0x104);
    sub6b8(sub);
    baseDtor(a);
    operatorDelete(a);
}
