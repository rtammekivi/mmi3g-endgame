/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S092e3c60C1ERK9P092e3c60S2_=0x080bc2a0 _ZN9S092f9240C1ERK9P092f9240S2_=0x080bc2a0 _ZN9S0930842cC1ERK9P0930842cS2_=0x080bc2a0 _ZN9S0930e4acC1ERK9P0930e4acS2_=0x080bc2a0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct P092e3c60 { int x, y; P092e3c60(int a, int b) : x(a), y(b) {} };
struct S092e3c60 {
    int v[4];
    S092e3c60(const P092e3c60 &, const P092e3c60 &);
    S092e3c60(const S092e3c60 &);
};
S092e3c60 f092e3c60() __asm__("FUN_092e3c60");
S092e3c60 f092e3c60()
{
    return S092e3c60(P092e3c60(0, 0), P092e3c60(1, 1));
}

struct P092f9240 { int x, y; P092f9240(int a, int b) : x(a), y(b) {} };
struct S092f9240 {
    int v[4];
    S092f9240(const P092f9240 &, const P092f9240 &);
    S092f9240(const S092f9240 &);
};
S092f9240 f092f9240() __asm__("FUN_092f9240");
S092f9240 f092f9240()
{
    return S092f9240(P092f9240(0, 0), P092f9240(1, 1));
}

struct P0930842c { int x, y; P0930842c(int a, int b) : x(a), y(b) {} };
struct S0930842c {
    int v[4];
    S0930842c(const P0930842c &, const P0930842c &);
    S0930842c(const S0930842c &);
};
S0930842c f0930842c() __asm__("FUN_0930842c");
S0930842c f0930842c()
{
    return S0930842c(P0930842c(0, 0), P0930842c(1, 1));
}

struct P0930e4ac { int x, y; P0930e4ac(int a, int b) : x(a), y(b) {} };
struct S0930e4ac {
    int v[4];
    S0930e4ac(const P0930e4ac &, const P0930e4ac &);
    S0930e4ac(const S0930e4ac &);
};
S0930e4ac f0930e4ac() __asm__("FUN_0930e4ac");
S0930e4ac f0930e4ac()
{
    return S0930e4ac(P0930e4ac(0, 0), P0930e4ac(1, 1));
}
