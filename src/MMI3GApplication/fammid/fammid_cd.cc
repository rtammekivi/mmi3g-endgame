/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct R083be230 {
    int a;
    int b;
    ~R083be230() {}
};
void g083be230(void *x, void *y, int c) __asm__("FUN_08077670");
R083be230 f083be230(int *x, int b) __asm__("FUN_083be230");
R083be230 f083be230(int *x, int b)
{
    R083be230 r;
    r.a = *x;
    g083be230(x, &r, b);
    return r;
}
