/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E0829455cD1Ev=0x08295c28 _ZN9E08294f9cD1Ev=0x08295c28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E0829455c {
    ~E0829455c();
    char m[44];
};
struct X0829455c {
    int vp;
    E0829455c e[10];
};
void f0829455c(X0829455c *x) __asm__("FUN_0829455c");
void f0829455c(X0829455c *x)
{
    x->vp = 0x945c42c;
    if (x->e) {
        E0829455c *p = x->e + 10;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E0829455c();
        goto top;
    done:;
    }
}

struct E08294f9c {
    ~E08294f9c();
    char m[44];
};
struct X08294f9c {
    int vp;
    E08294f9c e[10];
};
void f08294f9c(X08294f9c *x) __asm__("FUN_08294f9c");
void f08294f9c(X08294f9c *x)
{
    x->vp = 0x945c42c;
    if (x->e) {
        E08294f9c *p = x->e + 10;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E08294f9c();
        goto top;
    done:;
    }
}
