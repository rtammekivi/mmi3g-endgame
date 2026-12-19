/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct Sv {
    virtual void v0();
};
struct W086987cc {
    bool chk(Sv *s) __asm__("FUN_086987cc");
};
bool W086987cc::chk(Sv *s)
{
    bool t;
    if ((*(int (**)(Sv *, void *))(*(char **)s + 28))(s, (char *)this + 24))
        t = 1;
    else
        t = 0;
    return t;
}

struct W086987ee {
    bool chk(Sv *s) __asm__("FUN_086987ee");
};
bool W086987ee::chk(Sv *s)
{
    bool t;
    if ((*(int (**)(Sv *, void *))(*(char **)s + 20))(s, (char *)this + 36))
        t = 1;
    else
        t = 0;
    return t;
}
