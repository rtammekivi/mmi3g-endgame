/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9M082bfd34D1Ev=0x082bf9d0 _ZN9M082bff0cD1Ev=0x082bf9d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct M082bfd34 {
    ~M082bfd34();
    int v;
};
struct E082bfd34 {
    char a[8];
    M082bfd34 m;
    char r[12];
};
struct X082bfd34 {
    int vp;
    E082bfd34 e[33];
};
void f082bfd34(X082bfd34 *x) __asm__("FUN_082bfd34");
void f082bfd34(X082bfd34 *x)
{
    x->vp = 0x9467240;
    if (x->e) {
        E082bfd34 *p = x->e + 33;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->m.~M082bfd34();
        goto top;
    done:;
    }
}

struct M082bff0c {
    ~M082bff0c();
    int v;
};
struct E082bff0c {
    char a[8];
    M082bff0c m;
    char r[12];
};
struct X082bff0c {
    int vp;
    E082bff0c e[33];
};
void f082bff0c(X082bff0c *x) __asm__("FUN_082bff0c");
void f082bff0c(X082bff0c *x)
{
    x->vp = 0x9467240;
    if (x->e) {
        E082bff0c *p = x->e + 33;
    top:
        if (x->e == p)
            goto done;
        --p;
        p->m.~M082bff0c();
        goto top;
    done:;
    }
}
