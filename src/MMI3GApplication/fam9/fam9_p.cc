/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
char *get9(int, int, int) __asm__("FUN_08c5dddc");
void tinit(char *) __asm__("FUN_080a17bc");
void tfini(char *) __asm__("FUN_080a17d8");
int f084eda20(int a, int b) __asm__("FUN_084eda20");
int f084eda20(int a, int b)
{
    int r = 0;
    char t[20];
    tinit(t);
    char *o = get9(a, b, 9);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 44))(o);
    tfini(t);
    return r;
}

int f084eda7c(int a, int b) __asm__("FUN_084eda7c");
int f084eda7c(int a, int b)
{
    int r = 0;
    char t[20];
    tinit(t);
    char *o = get9(a, b, 4);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 44))(o);
    tfini(t);
    return r;
}

int f084edb40(int a, int b) __asm__("FUN_084edb40");
int f084edb40(int a, int b)
{
    int r = 0;
    char t[20];
    tinit(t);
    char *o = get9(a, b, 1);
    if (o)
        r = (*(int (**)(char *))(*(char **)o + 64 + 44))(o);
    tfini(t);
    return r;
}
int other() __asm__("FUN_08c57b9c");

int f084edad8(int a, int b) __asm__("FUN_084edad8");
int f084edad8(int a, int b)
{
    int r;
    char t[20];
    tinit(t);
    char *o = get9(a, b, 3);
    if (o) {
        r = (*(int (**)(char *))(*(char **)o + 64 + 20))(o);
        tfini(t);
        return r;
    }
    int q = other();
    tfini(t);
    return q;
}
