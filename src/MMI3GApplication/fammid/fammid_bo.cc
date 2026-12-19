/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M082bff54D1Ev=0x082bf9d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M082bff54 {
    ~M082bff54();
    int v;
};
struct E082bff54 {
    char a[8];
    M082bff54 m;
    char r[12];
};
struct X082bff54 {
    int vp;
    E082bff54 e[33];
};
void del082bff54(void *p) __asm__("FUN_0807e414");
void f082bff54(X082bff54 *x) __asm__("FUN_082bff54");
void f082bff54(X082bff54 *x)
{
    x->vp = 0x9467240;
    if (x->e) {
        E082bff54 *p = x->e + 33;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->m.~M082bff54();
        goto top;
    done:;
    }
    del082bff54(x);
}
