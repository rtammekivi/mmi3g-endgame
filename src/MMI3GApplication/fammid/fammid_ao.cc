/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E082c254e { int a, b; };
struct L082c254e {
    int h;
    E082c254e e[32];
    char pad[0];
    unsigned n;
};
void f082c254e(L082c254e *l, const E082c254e &e) __asm__("FUN_082c254e");
void f082c254e(L082c254e *l, const E082c254e &e)
{
    if (l->n < 32) {
        l->e[l->n] = e;
        l->n++;
    }
}

struct E082c2ba2 { int a, b; };
struct L082c2ba2 {
    int h;
    E082c2ba2 e[32];
    char pad[0];
    unsigned n;
};
void f082c2ba2(L082c2ba2 *l, const E082c2ba2 &e) __asm__("FUN_082c2ba2");
void f082c2ba2(L082c2ba2 *l, const E082c2ba2 &e)
{
    if (l->n < 32) {
        l->e[l->n] = e;
        l->n++;
    }
}
