/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN2SbC1EPKc=0x08609af8 _ZN2SbD1Ev=0x08609ae0 _ZN3CtxC1Ev=0x086e6200 _ZN3CtxD1Ev=0x086e6554 */
struct Sb {
    Sb(const char *s);
    ~Sb();
    int m[3];
};
struct Ctx {
    Ctx();
    ~Ctx();
    int run(const Sb &s, int f) __asm__("FUN_086e732c");
    char b[200];
};
extern const char sC08638da0[] __asm__("s_095aef44");
int cx08638da0() __asm__("FUN_08638da0");
int cx08638da0()
{
    Ctx c;
    return c.run(Sb(sC08638da0), 0);
}

extern const char sC086d507c[] __asm__("s_095caeb0");
int cx086d507c() __asm__("FUN_086d507c");
int cx086d507c()
{
    Ctx c;
    return c.run(Sb(sC086d507c), 0);
}

extern const char sC086d50e0[] __asm__("s_095caed4");
int cx086d50e0() __asm__("FUN_086d50e0");
int cx086d50e0()
{
    Ctx c;
    return c.run(Sb(sC086d50e0), 0);
}
