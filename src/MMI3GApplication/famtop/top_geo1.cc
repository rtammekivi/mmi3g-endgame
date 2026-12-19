/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P { unsigned x, y; };
typedef unsigned long long U;
unsigned char f092560dc(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092560dc");
unsigned char f092560dc(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f09256502(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_09256502");
unsigned char f09256502(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f09256552(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_09256552");
unsigned char f09256552(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925a8e0(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925a8e0");
unsigned char f0925a8e0(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925ad06(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925ad06");
unsigned char f0925ad06(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}

unsigned char f0925ad56(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925ad56");
unsigned char f0925ad56(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - d.y) * (a.x - b.x);
    U r = (U)(d.y - b.y) * (c.x - a.x);
    return l <= r ? 255 : 0;
}
