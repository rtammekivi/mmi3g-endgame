/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct P { unsigned x, y; };
typedef unsigned long long U;
unsigned char f0925608c(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925608c");
unsigned char f0925608c(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}

unsigned char f092561d8(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092561d8");
unsigned char f092561d8(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}

unsigned char f092562c4(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_092562c4");
unsigned char f092562c4(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}

unsigned char f0925a890(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925a890");
unsigned char f0925a890(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}

unsigned char f0925a9dc(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925a9dc");
unsigned char f0925a9dc(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}

unsigned char f0925aac8(const P &a, const P &b, const P &c, const P &d) __asm__("FUN_0925aac8");
unsigned char f0925aac8(const P &a, const P &b, const P &c, const P &d)
{
    U l = (U)(c.y - a.y) * (d.x - b.x);
    U r = (U)(a.y - b.y) * (c.x - d.x);
    return l >= r ? 255 : 0;
}
