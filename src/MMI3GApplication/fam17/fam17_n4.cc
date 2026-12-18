/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:                                      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
char *castObj(char *, int, int, int, char **) __asm__("FUN_08c65998");
int flagTest(char *, int) __asm__("FUN_0809b520");
void flagSet(char *, int) __asm__("FUN_0809b566");
int f0818c118(char *self, int a, int c) __asm__("FUN_0818c118");
int f0818c118(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f0818f6d8(char *self, int a, int c) __asm__("FUN_0818f6d8");
int f0818f6d8(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f0818f750(char *self, int a, int c) __asm__("FUN_0818f750");
int f0818f750(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f08197518(char *self, int a, int c) __asm__("FUN_08197518");
int f08197518(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f08197edc(char *self, int a, int c) __asm__("FUN_08197edc");
int f08197edc(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f08197f54(char *self, int a, int c) __asm__("FUN_08197f54");
int f08197f54(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f08197fcc(char *self, int a, int c) __asm__("FUN_08197fcc");
int f08197fcc(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f08198044(char *self, int a, int c) __asm__("FUN_08198044");
int f08198044(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f08198134(char *self, int a, int c) __asm__("FUN_08198134");
int f08198134(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 5, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 5) && r)
            flagSet(v + 132, 5);
    }
    return r;
}

int f081a17c0(char *self, int a, int c) __asm__("FUN_081a17c0");
int f081a17c0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f081a1838(char *self, int a, int c) __asm__("FUN_081a1838");
int f081a1838(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f081a18b0(char *self, int a, int c) __asm__("FUN_081a18b0");
int f081a18b0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f081a3300(char *self, int a, int c) __asm__("FUN_081a3300");
int f081a3300(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 76))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f081a3378(char *self, int a, int c) __asm__("FUN_081a3378");
int f081a3378(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 76))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f081a33f0(char *self, int a, int c) __asm__("FUN_081a33f0");
int f081a33f0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f081f9260(char *self, int a, int c) __asm__("FUN_081f9260");
int f081f9260(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f081f92d8(char *self, int a, int c) __asm__("FUN_081f92d8");
int f081f92d8(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f081f9350(char *self, int a, int c) __asm__("FUN_081f9350");
int f081f9350(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f081f97c8(char *self, int a, int c) __asm__("FUN_081f97c8");
int f081f97c8(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f081f9ed0(char *self, int a, int c) __asm__("FUN_081f9ed0");
int f081f9ed0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f081f9f48(char *self, int a, int c) __asm__("FUN_081f9f48");
int f081f9f48(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 8, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f091f85d8(char *self, int a, int c) __asm__("FUN_091f85d8");
int f091f85d8(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f091f8740(char *self, int a, int c) __asm__("FUN_091f8740");
int f091f8740(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f091f8cd0(char *self, int a, int c) __asm__("FUN_091f8cd0");
int f091f8cd0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f091f8dc0(char *self, int a, int c) __asm__("FUN_091f8dc0");
int f091f8dc0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f091f8e38(char *self, int a, int c) __asm__("FUN_091f8e38");
int f091f8e38(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f091f8eb0(char *self, int a, int c) __asm__("FUN_091f8eb0");
int f091f8eb0(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 4, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 4) && r)
            flagSet(v + 132, 4);
    }
    return r;
}

int f091f948c(char *self, int a, int c) __asm__("FUN_091f948c");
int f091f948c(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f091f957c(char *self, int a, int c) __asm__("FUN_091f957c");
int f091f957c(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f091f95f4(char *self, int a, int c) __asm__("FUN_091f95f4");
int f091f95f4(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f091f966c(char *self, int a, int c) __asm__("FUN_091f966c");
int f091f966c(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 4, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 4) && r)
            flagSet(v + 132, 4);
    }
    return r;
}

int f091f96e4(char *self, int a, int c) __asm__("FUN_091f96e4");
int f091f96e4(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 5, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 5) && r)
            flagSet(v + 132, 5);
    }
    return r;
}

int f091fc654(char *self, int a, int c) __asm__("FUN_091fc654");
int f091fc654(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 0, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 0) && r)
            flagSet(v + 132, 0);
    }
    return r;
}

int f091fc6cc(char *self, int a, int c) __asm__("FUN_091fc6cc");
int f091fc6cc(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f091fc744(char *self, int a, int c) __asm__("FUN_091fc744");
int f091fc744(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f091fc7bc(char *self, int a, int c) __asm__("FUN_091fc7bc");
int f091fc7bc(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 3, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 80))(o, c);
        if (!flagTest(v + 132, 3) && r)
            flagSet(v + 132, 3);
    }
    return r;
}

int f091fc834(char *self, int a, int c) __asm__("FUN_091fc834");
int f091fc834(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 4, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 68))(o, c);
        if (!flagTest(v + 132, 4) && r)
            flagSet(v + 132, 4);
    }
    return r;
}
