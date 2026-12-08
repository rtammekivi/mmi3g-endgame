/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int flagTest(char *a, int k) __asm__("FUN_0809b520");
void flagSet(char *a, int k) __asm__("FUN_0809b566");

int f084e4794(char *self) __asm__("FUN_084e4794");
int f084e4794(char *self)
{
    int r = 0;
    if (!flagTest(self + 388, 0)) {
        flagSet(self + 388, 0);
        r = 1;
    }
    return r;
}
int f084e61fc(char *self) __asm__("FUN_084e61fc");
int f084e61fc(char *self)
{
    int r = 0;
    if (!flagTest(self + 388, 0)) {
        flagSet(self + 388, 0);
        r = 1;
    }
    return r;
}
int f084ea9e0(char *self) __asm__("FUN_084ea9e0");
int f084ea9e0(char *self)
{
    int r = 0;
    if (!flagTest(self + 388, 0)) {
        flagSet(self + 388, 0);
        r = 1;
    }
    return r;
}
int f084eb19c(char *self) __asm__("FUN_084eb19c");
int f084eb19c(char *self)
{
    int r = 0;
    if (!flagTest(self + 388, 0)) {
        flagSet(self + 388, 0);
        r = 1;
    }
    return r;
}

char *castObj(char *, int, int, int, char **) __asm__("FUN_08c65998");
int f084e6558(char *self, int a, int c) __asm__("FUN_084e6558");
int f084e6558(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 56))(o, c);
        if (!flagTest(v + 0x84, 0) && r)
            flagSet(v + 0x84, 0);
    }
    return r;
}
int f084e6b30(char *self, int a, int c) __asm__("FUN_084e6b30");
int f084e6b30(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 0x84, 0) && r)
            flagSet(v + 0x84, 0);
    }
    return r;
}
int f084e7fa4(char *self, int a, int c) __asm__("FUN_084e7fa4");
int f084e7fa4(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 0x84, 1) && r)
            flagSet(v + 0x84, 1);
    }
    return r;
}
int f084e801c(char *self, int a, int c) __asm__("FUN_084e801c");
int f084e801c(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 0x84, 2) && r)
            flagSet(v + 0x84, 2);
    }
    return r;
}
int f084e8094(char *self, int a, int c) __asm__("FUN_084e8094");
int f084e8094(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 0x84, 3) && r)
            flagSet(v + 0x84, 3);
    }
    return r;
}
int f084e7f2c(char *self, int a, int c) __asm__("FUN_084e7f2c");
int f084e7f2c(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, (unsigned char)c);
        if (!flagTest(v + 0x84, 0) && r)
            flagSet(v + 0x84, 0);
    }
    return r;
}

int dflt0809be18() __asm__("FUN_0809be18");
int f084e6ba8(char *self, int a) __asm__("FUN_084e6ba8");
int f084e6ba8(char *self, int a)
{
    char *v = 0;
    char *o = castObj(self, a, 0, 13, &v);
    if (o && v)
        return (*(int (**)(char *))(*(char **)o + 88))(o);
    return dflt0809be18();
}
