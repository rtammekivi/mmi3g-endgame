/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P { unsigned x, y; };
typedef unsigned long long U;
unsigned char f0925645e(const P &a, const P &b, const P &c) __asm__("FUN_0925645e");
unsigned char f0925645e(const P &a, const P &b, const P &c)
{
    U l = (U)(a.y - c.y) * (a.x - b.x);
    U r = (U)(b.y - a.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f092564b0(const P &a, const P &b, const P &c) __asm__("FUN_092564b0");
unsigned char f092564b0(const P &a, const P &b, const P &c)
{
    U l = (U)(a.y - c.y) * (a.x - b.x);
    U r = (U)(b.y - a.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925ac62(const P &a, const P &b, const P &c) __asm__("FUN_0925ac62");
unsigned char f0925ac62(const P &a, const P &b, const P &c)
{
    U l = (U)(a.y - c.y) * (a.x - b.x);
    U r = (U)(b.y - a.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925acb4(const P &a, const P &b, const P &c) __asm__("FUN_0925acb4");
unsigned char f0925acb4(const P &a, const P &b, const P &c)
{
    U l = (U)(a.y - c.y) * (a.x - b.x);
    U r = (U)(b.y - a.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}
