/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
int g108502710(char *, int) __asm__("FUN_0809b520");
void g208502710(char *, int) __asm__("FUN_0809b566");
int f08502710(char *s) __asm__("FUN_08502710");
int f08502710(char *s)
{
    int r = 0;
    if (!g108502710(s + 0x184, 0)) {
        g208502710(s + 0x184, 0);
        r = 1;
    }
    return r;
}
int g108541b30(char *, int *) __asm__("FUN_08073e94");
void g208541b30(char *, int, int) __asm__("FUN_080dda68");
void f08541b30(char *s, int a) __asm__("FUN_08541b30");
void f08541b30(char *s, int a)
{
    int k = a;
    int i = g108541b30(s + 12, &k);
    if (i >= 0)
        g208541b30(s + 12, i, i);
}
struct O08559ac0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual int v11(int); virtual int v12(int); };
int f08559ac0(O08559ac0 *s, int *a) __asm__("FUN_08559ac0");
int f08559ac0(O08559ac0 *s, int *a)
{
    int r = s->v12(*a);
    if (r >= 0)
        return s->v11(r);
    return 0;
}

int f08569bee(char *s) __asm__("FUN_08569bee");
int f08569bee(char *s)
{
    char *p = *(char **)(s + 52);
    char *q = p + 0xc0;
    if (*(int *)(p + 0x117c) != 2)
        return 1;
    return *(int *)q;
}

int g10851ab40(char *, char *) __asm__("FUN_08c7b90c");
int g20851ab40(char *, char *) __asm__("FUN_08521fbe");
char *f0851ab40(char *t, char *o) __asm__("FUN_0851ab40");
char *f0851ab40(char *t, char *o)
{
    if (t != o) {
        g10851ab40(t, o);
        g20851ab40(t + 72, o + 72);
    }
    return t;
}
