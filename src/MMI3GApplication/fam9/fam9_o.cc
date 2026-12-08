/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
char *get9(int, int, int) __asm__("FUN_08c5dddc");
int f084ebe44(int a, int b) __asm__("FUN_084ebe44");
int f084ebe44(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 5);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 60))(o);
    return r;
}

int f084ebe78(int a, int b) __asm__("FUN_084ebe78");
int f084ebe78(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 6);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 44))(o);
    return r;
}

int f084ebeac(int a, int b) __asm__("FUN_084ebeac");
int f084ebeac(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 7);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 48))(o);
    return r;
}

int f084ebee0(int a, int b) __asm__("FUN_084ebee0");
int f084ebee0(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 8);
    if (o)
        r = (*(int (**)(char *, int))(*(char **)o + 64 + 36))(o, 2);
    return r;
}
