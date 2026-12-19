/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E08261f04D1Ev=0x08261ef4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E08261f04 {
    ~E08261f04();
    char m[36];
};
struct X08261f04 {
    char h[16];
    E08261f04 e[1024];
};
void f08261f04(X08261f04 *x) __asm__("FUN_08261f04");
void f08261f04(X08261f04 *x)
{
    if (x->e) {
        E08261f04 *p = x->e + 1024;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->~E08261f04();
        goto top;
    done:;
    }
}
