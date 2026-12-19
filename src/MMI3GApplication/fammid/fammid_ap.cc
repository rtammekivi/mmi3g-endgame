/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E082cf7e8 { int a, b; };
void f082cf7e8(E082cf7e8 *a, int from, int to, E082cf7e8 v) __asm__("FUN_082cf7e8");
void f082cf7e8(E082cf7e8 *a, int from, int to, E082cf7e8 v)
{
    if (a)
        for (int i = from; i <= to; i++)
            a[i] = v;
}

struct E082d10d0 { int a, b; };
void f082d10d0(E082d10d0 *a, int from, int to, E082d10d0 v) __asm__("FUN_082d10d0");
void f082d10d0(E082d10d0 *a, int from, int to, E082d10d0 v)
{
    if (a)
        for (int i = from; i <= to; i++)
            a[i] = v;
}
