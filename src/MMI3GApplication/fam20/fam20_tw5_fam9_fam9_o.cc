/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
char *get9(int, int, int) __asm__("FUN_08c5e1f0");
int f08c6bccc(int a, int b) __asm__("FUN_08c6bccc");
int f08c6bccc(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 1);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 48))(o);
    return r;
}

char *get9(int, int, int) __asm__("FUN_08c5e1f0");
int f08c6bd00(int a, int b) __asm__("FUN_08c6bd00");
int f08c6bd00(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 2);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 48))(o);
    return r;
}

char *get9(int, int, int) __asm__("FUN_08c5e1f0");
int f08c6bd34(int a, int b) __asm__("FUN_08c6bd34");
int f08c6bd34(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 3);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 32))(o);
    return r;
}

char *get9(int, int, int) __asm__("FUN_08c5e1f0");
int f08c6bd68(int a, int b) __asm__("FUN_08c6bd68");
int f08c6bd68(int a, int b)
{
    int r = 0;
    char *o = get9(a, b, 4);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 48))(o);
    return r;
}
