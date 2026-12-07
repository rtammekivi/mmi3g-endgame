/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing  -fno-rerun-cse-after-loop */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileA[] __asm__("s_095a59a4");

void g0842ebb4(int a, int b) __asm__("FUN_0842ebb4");
void f0842ec34() __asm__("FUN_0842ec34");
void f0842ec34()
{
    g0842ebb4(0, 0xffff);
}

int f0860160c(char *o) __asm__("FUN_0860160c");
int f0860160c(char *o)
{
    (*(void (**)(char *))(*(char **)o + 60))(o);
    return 1;
}

int f08601634(char *o) __asm__("FUN_08601634");
int f08601634(char *o)
{
    (*(void (**)(char *))(*(char **)o + 56))(o);
    return 1;
}

extern char *g09a38404 __asm__("d_09a38404");
int f08607154() __asm__("FUN_08607154");
int f08607154()
{
    char *o = g09a38404;
    if (o)
        (*(void (**)(char *))(*(char **)o + 40))(o);
    return 0;
}

void g086a54fc(char *p) __asm__("FUN_086a54fc");
void f0860a7ac(char *self) __asm__("FUN_0860a7ac");
void f0860a7ac(char *self)
{
    g086a54fc(self + 0x468);
}

void g086a5514(char *p) __asm__("FUN_086a5514");
void f0860af44(char *self) __asm__("FUN_0860af44");
void f0860af44(char *self)
{
    g086a5514(self + 0x468);
}

void g08630118(char *p) __asm__("FUN_08630118");
void f0860af20(char *self) __asm__("FUN_0860af20");
void f0860af20(char *self)
{
    g08630118(self + 40);
}

void a0860a998(char *p, int q) __asm__("FUN_08630704");
void b0860a998(char *p, int q) __asm__("FUN_086a5bac");
void f0860a998(char *self, int q) __asm__("FUN_0860a998");
void f0860a998(char *self, int q)
{
    a0860a998(self + 40, q);
    b0860a998(self + 0x468, q);
}

void a0860a9d8(char *p, int q) __asm__("FUN_0863074c");
void b0860a9d8(char *p, int q) __asm__("FUN_086a5c00");
void f0860a9d8(char *self, int q) __asm__("FUN_0860a9d8");
void f0860a9d8(char *self, int q)
{
    a0860a9d8(self + 40, q);
    b0860a9d8(self + 0x468, q);
}

void a0860ab20(char *p, int q) __asm__("FUN_086309b8");
void b0860ab20(char *p, int q) __asm__("FUN_0869c560");
void f0860ab20(char *self, int q) __asm__("FUN_0860ab20");
void f0860ab20(char *self, int q)
{
    a0860ab20(self + 40, q);
    b0860ab20(self + 0x164, q);
}

void a08373494(char *p) __asm__("FUN_08c6d80c");
void b08373494(char *p) __asm__("FUN_0809e5c4");
void f08373494(char *self) __asm__("FUN_08373494");
void f08373494(char *self)
{
    a08373494(self);
    b08373494(self + 0x1a8);
}
void f08373c74(char *self) __asm__("FUN_08373c74");
void f08373c74(char *self)
{
    a08373494(self);
    b08373494(self + 0x1a8);
}

void f0860a340(char *self, int *a, int *c) __asm__("FUN_0860a340");
void f0860a340(char *self, int *a, int *c)
{
    if (*c == 2)
        *(int *)(self + 0x740) = *a;
}

void f0860aac4(int *self, int a, int b) __asm__("FUN_0860aac4");
void f0860aac4(int *self, int a, int b)
{
    self[0] = a;
    self[1] = b;
    if (a == 0)
        hbAssertFailed(45, fileA);
}

void g08912b44a(char *p) __asm__("FUN_0890e76c");
void g08912b44b(char *p) __asm__("FUN_08911f70");
void f08912b44(char *self, int p) __asm__("FUN_08912b44");
void f08912b44(char *self, int p)
{
    if (p) {
        g08912b44a(self);
        g08912b44b(self);
    }
}

void g0860a070(char *p, int a, int b, int c, int e) __asm__("FUN_08719760");
void f0860a070(char *self, int a, int b, int c, int e) __asm__("FUN_0860a070");
void f0860a070(char *self, int a, int b, int c, int e)
{
    char *p = *(char **)(self + 20);
    if (p == 0)
        hbAssertFailed(0x24a, fileA);
    else
        g0860a070(p, a, b, c, e);
}

int g0860a2f8a(char *p) __asm__("FUN_080641d0");
void g0860a2f8b(void *a, char *p) __asm__("FUN_0863a7b8");
void f0860a2f8(char *self) __asm__("FUN_0860a2f8");
void f0860a2f8(char *self)
{
    char *p = self + 0x724;
    g0860a2f8a(p);
    g0860a2f8b(*(void **)(self + 0x720), p);
}
