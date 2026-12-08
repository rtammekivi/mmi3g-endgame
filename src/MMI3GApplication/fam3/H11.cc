/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4R65aC1EPKv=0x08609b84 _ZN4R641C1EPKv=0x08609b84 */
struct R65a {
    R65a(const void *);
    ~R65a();
    int m_[3];
};
struct R641 {
    R641(const void *);
    ~R641();
    int m_[3];
};

void a08623c4c(char *) __asm__("FUN_0862d6f0");
void b08623c4c(char *, int) __asm__("FUN_0862d470");
void f08623c4c(char *self, int *a) __asm__("FUN_08623c4c");
void f08623c4c(char *self, int *a)
{
    char *s = self + 496;
    a08623c4c(s);
    b08623c4c(s, *a);
}

void a08623f30(char *) __asm__("FUN_0862d968");
void b08623f30(char *, int *) __asm__("FUN_0862ddb8");
void f08623f30(char *self) __asm__("FUN_08623f30");
void f08623f30(char *self)
{
    char *s = self + 496;
    a08623f30(s);
    int x = 0;
    b08623f30(s, &x);
}

void a08623f78(char *) __asm__("FUN_0862d9a4");
void b08623f78(char *, short *) __asm__("FUN_0862de10");
void f08623f78(char *self) __asm__("FUN_08623f78");
void f08623f78(char *self)
{
    char *s = self + 496;
    a08623f78(s);
    short x = 0;
    b08623f78(s, &x);
}

void a08623e5c(char *) __asm__("FUN_0862d8f0");
int c08623e5c(int) __asm__("FUN_08676158");
void b08623e5c(char *, short *) __asm__("FUN_0862dcf8");
extern int g08623e5c __asm__("d_09a3843c");
void f08623e5c(char *self) __asm__("FUN_08623e5c");
void f08623e5c(char *self)
{
    char *s = self + 496;
    a08623e5c(s);
    short x = c08623e5c(g08623e5c);
    b08623e5c(s, &x);
}

void a0862401c(char *) __asm__("FUN_0862da24");
void u0862401c(int, int) __asm__("FUN_086769f0");
void v0862401c(char *, int) __asm__("FUN_0862d4c8");
extern int g0862401c __asm__("d_09a3843c");
void f0862401c(char *self, int *a) __asm__("FUN_0862401c");
void f0862401c(char *self, int *a)
{
    char *s = self + 496;
    a0862401c(s);
    u0862401c(g0862401c, *a);
    v0862401c(s, *a);
}

int g0865a7ac(R65a *, int) __asm__("FUN_086e3d10");
R65a f0865a7ac(int, const void *src, int n) __asm__("FUN_0865a7ac");
R65a f0865a7ac(int, const void *src, int n)
{
    R65a r(src);
    if (n > 0)
        g0865a7ac(&r, n);
    return r;
}

int g08641efc(R641 *, unsigned) __asm__("FUN_086e3a00");
R641 f08641efc(int, const void *src, unsigned n) __asm__("FUN_08641efc");
R641 f08641efc(int, const void *src, unsigned n)
{
    R641 r(src);
    if (n > 1)
        g08641efc(&r, n);
    return r;
}

int b0865c69c(char *, const char *) __asm__("FUN_08609dd0");
char *f0865c69c(char *self, const char *o) __asm__("FUN_0865c69c");
char *f0865c69c(char *self, const char *o)
{
    b0865c69c(self, o);
    self[12] = o[12];
    *(int *)(self + 16) = *(const int *)(o + 16);
    return self;
}
