/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E082e8da8D1Ev=0x082bc3ac _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E082e8da8 {
    ~E082e8da8();
    char m[148];
};
struct X082e8da8 {
    int vp;
    E082e8da8 e[16];
};
void del082e8da8(void *p) __asm__("FUN_0807e414");
void f082e8da8(X082e8da8 *x) __asm__("FUN_082e8da8");
void f082e8da8(X082e8da8 *x)
{
    x->vp = 0x947b528;
    if (x->e) {
        E082e8da8 *p = x->e + 16;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E082e8da8();
        goto top;
    done:;
    }
    del082e8da8(x);
}
