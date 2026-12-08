/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
int c08701680(char *) __asm__("FUN_087015cc");
int b08701680(char *) __asm__("FUN_08700418");
int d08701680(char *) __asm__("FUN_086fcee4");
int f08701680(char *self) __asm__("FUN_08701680");
int f08701680(char *self)
{
    int r;
    if (c08701680(self))
        r = b08701680(self);
    else {
        int x = b08701680(self);
        int y = d08701680(self);
        r = y + x;
    }
    return r;
}

int t08764fa4(char *, int) __asm__("FUN_0809b520");
void s08764fa4(char *, int) __asm__("FUN_0809b566");
int f08764fa4(char *self) __asm__("FUN_08764fa4");
int f08764fa4(char *self)
{
    char *p = self + 0x184;
    int r = 0;
    if (!t08764fa4(p, 1)) {
        s08764fa4(p, 1);
        r = 1;
    }
    return r;
}

void g0872b0e8(char *, int) __asm__("FUN_0872ac94");
void f0872b0e8(char *self, char a) __asm__("FUN_0872b0e8");
void f0872b0e8(char *self, char a)
{
    if (*(int *)(self + 0x138) != 2 || *(char *)(self + 0x104) != a) {
        *(char *)(self + 0x104) = a;
        g0872b0e8(self, 0xc000000c);
    }
}

int c0876d064(char *, char *) __asm__("FUN_08c7c580");
char *f0876d064(char *d, char *s) __asm__("FUN_0876d064");
char *f0876d064(char *d, char *s)
{
    if (s != d) {
        c0876d064(d + 8, s + 8);
        *(int *)d = *(int *)s;
        *(int *)(d + 4) = *(int *)(s + 4);
    }
    return d;
}

struct S0876d4fc { int a, b; };
void g0876d4fc(char *, S0876d4fc *) __asm__("FUN_0879fafc");
void f0876d4fc(char *self, const S0876d4fc *a) __asm__("FUN_0876d4fc");
void f0876d4fc(char *self, const S0876d4fc *a)
{
    S0876d4fc t = *a;
    g0876d4fc(self + 0x298, &t);
}
