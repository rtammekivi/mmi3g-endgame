/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1SC1EPKc=0x08078040 _ZN1SD1Ev=0x08077774 */
struct S {
    char b[4];
    S(const char *);
    ~S();
};
extern const char str0856e900[] __asm__("s_09562dd0");
void *alloc0856e900(int) __asm__("FUN_0807e738");
void ctor0856e900(void *, const S &, int, const S &, int, int, const int &) __asm__("FUN_08158e20");
void *f0856e900(int, int b, int c) __asm__("FUN_0856e900");
void *f0856e900(int, int b, int c)
{
    S x(str0856e900);
    S y(str0856e900);
    int k = 3;
    void *p = alloc0856e900(432);
    if (p)
        ctor0856e900(p, x, b, y, c, 1, k);
    return p;
}

extern const char str0856eaa0[] __asm__("s_0956307c");
void *alloc0856eaa0(int) __asm__("FUN_0807e738");
void ctor0856eaa0(void *, const S &, int, const S &, int, int, const int &) __asm__("FUN_08158e20");
void *f0856eaa0(int, int b, int c) __asm__("FUN_0856eaa0");
void *f0856eaa0(int, int b, int c)
{
    S x(str0856eaa0);
    S y(str0856eaa0);
    int k = 3;
    void *p = alloc0856eaa0(432);
    if (p)
        ctor0856eaa0(p, x, b, y, c, 1, k);
    return p;
}

extern const char str0856ec40[] __asm__("s_09563328");
void *alloc0856ec40(int) __asm__("FUN_0807e738");
void ctor0856ec40(void *, const S &, int, const S &, int, int, const int &) __asm__("FUN_08158e20");
void *f0856ec40(int, int b, int c) __asm__("FUN_0856ec40");
void *f0856ec40(int, int b, int c)
{
    S x(str0856ec40);
    S y(str0856ec40);
    int k = 3;
    void *p = alloc0856ec40(432);
    if (p)
        ctor0856ec40(p, x, b, y, c, 1, k);
    return p;
}

extern const char str0856ede0[] __asm__("s_095635d4");
void *alloc0856ede0(int) __asm__("FUN_0807e738");
void ctor0856ede0(void *, const S &, int, const S &, int, int, const int &) __asm__("FUN_08158e20");
void *f0856ede0(int, int b, int c) __asm__("FUN_0856ede0");
void *f0856ede0(int, int b, int c)
{
    S x(str0856ede0);
    S y(str0856ede0);
    int k = 3;
    void *p = alloc0856ede0(432);
    if (p)
        ctor0856ede0(p, x, b, y, c, 1, k);
    return p;
}
