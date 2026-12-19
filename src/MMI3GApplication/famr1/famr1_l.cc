/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct S082483f8 { int a; int b; unsigned f0 : 3, f3 : 1; };
void g082483f8(void *p, int k, int a, int f) __asm__("FUN_082482c0");
void f082483f8(S082483f8 *p) __asm__("FUN_082483f8");
void f082483f8(S082483f8 *p)
{
    g082483f8(&p->b, 2, p->a, p->f3);
}
