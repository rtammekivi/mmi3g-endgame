/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P { unsigned x, y; };
typedef unsigned long long U;
unsigned char f092565a2(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092565a2");
unsigned char f092565a2(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}

unsigned char f092565f2(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092565f2");
unsigned char f092565f2(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}

unsigned char f09256a0c(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_09256a0c");
unsigned char f09256a0c(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925ada6(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925ada6");
unsigned char f0925ada6(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925adf6(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925adf6");
unsigned char f0925adf6(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925b210(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925b210");
unsigned char f0925b210(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(a.y - c.y) * (b.x - d.x);
    U r = (U)(b.y - a.y) * (d.x - c.x);
    return l <= r ? 255 : 0;
}
