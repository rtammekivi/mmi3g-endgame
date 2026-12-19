/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E082e870cD1Ev=0x082bc3ac _ZN9E082e8d60D1Ev=0x082bc3ac _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E082e870c {
    ~E082e870c();
    char m[148];
};
struct X082e870c {
    int vp;
    E082e870c e[16];
};
void f082e870c(X082e870c *x) __asm__("FUN_082e870c");
void f082e870c(X082e870c *x)
{
    x->vp = 0x947b528;
    if (x->e) {
        E082e870c *p = x->e + 16;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E082e870c();
        goto top;
    done:;
    }
}

struct E082e8d60 {
    ~E082e8d60();
    char m[148];
};
struct X082e8d60 {
    int vp;
    E082e8d60 e[16];
};
void f082e8d60(X082e8d60 *x) __asm__("FUN_082e8d60");
void f082e8d60(X082e8d60 *x)
{
    x->vp = 0x947b528;
    if (x->e) {
        E082e8d60 *p = x->e + 16;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E082e8d60();
        goto top;
    done:;
    }
}
