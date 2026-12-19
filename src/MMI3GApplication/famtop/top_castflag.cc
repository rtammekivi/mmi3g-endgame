/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int flagTest(char *a, int k) __asm__("FUN_0809b520");
void flagSet(char *a, int k) __asm__("FUN_0809b566");
char *castObj(char *self, int a, int k, int t, char **v) __asm__("FUN_08c65998");
int f091f8650(char *self, int a, int c) __asm__("FUN_091f8650");
int f091f8650(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, (unsigned char)c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f091f86c8(char *self, int a, int c) __asm__("FUN_091f86c8");
int f091f86c8(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 2, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, (unsigned char)c);
        if (!flagTest(v + 132, 2) && r)
            flagSet(v + 132, 2);
    }
    return r;
}

int f091f8d48(char *self, int a, int c) __asm__("FUN_091f8d48");
int f091f8d48(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, (unsigned char)c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}

int f091f9504(char *self, int a, int c) __asm__("FUN_091f9504");
int f091f9504(char *self, int a, int c)
{
    int r = 0;
    char *v = (char *)r;
    char *o = castObj(self, a, 1, 6, &v);
    if (o && v) {
        r = (*(int (**)(char *, int))(*(char **)o + 64))(o, (unsigned char)c);
        if (!flagTest(v + 132, 1) && r)
            flagSet(v + 132, 1);
    }
    return r;
}
