/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E08294fe0D1Ev=0x08295c28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E08294fe0 {
    ~E08294fe0();
    char m[44];
};
struct X08294fe0 {
    int vp;
    E08294fe0 e[10];
};
void del08294fe0(void *p) __asm__("FUN_0807e414");
void f08294fe0(X08294fe0 *x) __asm__("FUN_08294fe0");
void f08294fe0(X08294fe0 *x)
{
    x->vp = 0x945c42c;
    if (x->e) {
        E08294fe0 *p = x->e + 10;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E08294fe0();
        goto top;
    done:;
    }
    del08294fe0(x);
}
