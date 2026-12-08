/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f0888630a(int *p) __asm__("FUN_0888630a");
void f0888630a(int *p)
{
    int x = *p;
    *p = x > 0 ? x - 1 : 0;
}

void f0896ca54(int *p) __asm__("FUN_0896ca54");
void f0896ca54(int *p)
{
    int x = *p;
    *p = x > 0 ? x - 1 : 0;
}
