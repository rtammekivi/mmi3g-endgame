/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9X09341720C1Ev=0x093416d0 _Znwj=0x0807e738 */
int lockMutex(void *) __asm__("FUN_0804c770");
int unlockMutex(void *) __asm__("FUN_0804bd28");
struct MutexGuard {
    void *m;
    MutexGuard(void *p) : m(p) { lockMutex(p); }
    ~MutexGuard() { unlockMutex(m); }
};
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern char mtx09340f3c[] __asm__("d_09d8aa34");
extern const char file09340f3c[] __asm__("s_09a1179c");
void g09262738(char *, int) __asm__("FUN_0933fe74");
void f09262738(char *self, int a) __asm__("FUN_09262738");
void f09262738(char *self, int a)
{
    MutexGuard g(self + 0x690);
    g09262738(self, a);
}
void f092d3fec(char *self, int a) __asm__("FUN_092d3fec");
void f092d3fec(char *self, int a)
{
    MutexGuard g(self + 0x3f0);
    char *p = *(char **)(self + 0x21c);
    if (p)
        (*(void (**)(char *, int))(*(char **)p + 156))(p, a);
}
void g092d42b4(char *, int) __asm__("FUN_092f68b8");
void f092d42b4(char *self, int *a) __asm__("FUN_092d42b4");
void f092d42b4(char *self, int *a)
{
    MutexGuard g(self + 0x3f0);
    char *p = *(char **)(self + 0x214);
    if (p)
        g092d42b4(p, *a);
}
void g092d48a4(char *, int) __asm__("FUN_08d0cfbc");
void f092d48a4(char *self, int a, int b) __asm__("FUN_092d48a4");
void f092d48a4(char *self, int a, int b)
{
    MutexGuard g(self + 0x54c);
    g092d48a4(self + 0x474, a);
    if (b > *(int *)(self + 0x484))
        *(int *)(self + 0x484) = b;
}
void g092d8f74(char *) __asm__("FUN_092d8898");
void f092d8f74(char *self, int a) __asm__("FUN_092d8f74");
void f092d8f74(char *self, int a)
{
    MutexGuard g(self + 0x3f0);
    char *p = *(char **)(self + 0x21c);
    if (p)
        (*(void (**)(char *, int))(*(char **)p + 92))(p, a);
    g092d8f74(self);
}
void f0933e7a8(char *self) __asm__("FUN_0933e7a8");
void f0933e7a8(char *self)
{
    MutexGuard g(self + 0x304);
    *(int *)(self + 0x1d0) = 0;
    *(double *)(self + 0x1f4) = 0.0;
}
struct R0933ea74 {
    R0933ea74(const R0933ea74 &);
    int m[2];
};
R0933ea74 g0933ea74(char *, int, int) __asm__("FUN_09342b70");
R0933ea74 f0933ea74(char *self, int a) __asm__("FUN_0933ea74");
R0933ea74 f0933ea74(char *self, int a)
{
    MutexGuard g(self + 0x304);
    return g0933ea74(self + 12, a, 0);
}
int g0933ed14(char *, int, double) __asm__("FUN_09342864");
int f0933ed14(char *self, int a, double d) __asm__("FUN_0933ed14");
int f0933ed14(char *self, int a, double d)
{
    MutexGuard g(self + 0x304);
    return g0933ed14(self + 12, a, d);
}
void g0933f04c(char *, int) __asm__("FUN_093464cc");
void f0933f04c(char *self, int a) __asm__("FUN_0933f04c");
void f0933f04c(char *self, int a)
{
    MutexGuard g(self + 0x304);
    if (a)
        g0933f04c(self + 12, a);
}
void g0933ff98(char *, int) __asm__("FUN_0933ff60");
void f0933ff98(char *self, int a) __asm__("FUN_0933ff98");
void f0933ff98(char *self, int a)
{
    MutexGuard g(self + 0x304);
    g0933ff98(self + 0x13c, a);
}
void g093401c8(char *, int) __asm__("FUN_0933ff60");
void h093401c8(char *, int, int, int) __asm__("FUN_09340054");
void f093401c8(char *self, int a) __asm__("FUN_093401c8");
void f093401c8(char *self, int a)
{
    MutexGuard g(self + 0x304);
    char *l = self + 0x13c;
    g093401c8(l, a);
    h093401c8(l, *(int *)l, 1, a);
}
void f09340f3c(char **self, char **a) __asm__("FUN_09340f3c");
void f09340f3c(char **self, char **a)
{
    MutexGuard g(mtx09340f3c);
    *self = *a;
    if (!*self)
        hbAssertFailed(78, file09340f3c);
    ++*(int *)(*self + 64);
}
void f09340f98(char **self) __asm__("FUN_09340f98");
void f09340f98(char **self)
{
    MutexGuard g(mtx09340f3c);
    if (!*self)
        hbAssertFailed(121, file09340f3c);
    *(int *)(*self + 68) = *(int *)(*self + 72);
    *(int *)(*self + 72) = 0;
}
struct X09341720 {
    X09341720();
    char m[80];
};
void f09341720(X09341720 **self) __asm__("FUN_09341720");
void f09341720(X09341720 **self)
{
    MutexGuard g(mtx09340f3c);
    *self = new X09341720;
}
void g09346e04(int, unsigned, char *) __asm__("FUN_08c861c4");
void f09346e04(char *self, int a) __asm__("FUN_09346e04");
void f09346e04(char *self, int a)
{
    MutexGuard g(self + 24);
    *(int *)(self + 32) = a;
    if (a)
        g09346e04(a, 0xc0000000, self);
}
