/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P { unsigned x, y; };
typedef unsigned long long U;
unsigned char f09256824(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_09256824");
unsigned char f09256824(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f092568c2(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092568c2");
unsigned char f092568c2(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f09256a5c(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_09256a5c");
unsigned char f09256a5c(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925b028(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925b028");
unsigned char f0925b028(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925b0c6(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925b0c6");
unsigned char f0925b0c6(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925b260(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925b260");
unsigned char f0925b260(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(b.y - d.y) * (a.x - c.x);
    U r = (U)(d.y - c.y) * (b.x - a.x);
    return l <= r ? 255 : 0;
}
