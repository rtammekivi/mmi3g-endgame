/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void f082c32a4(int *p) __asm__("FUN_082c32a4");
void f082c32a4(int *p)
{
    for (int i = 0; i < 5; i++)
        p[i] = 0;
}

void f083397bc(int *p) __asm__("FUN_083397bc");
void f083397bc(int *p)
{
    for (int i = 0; i < 4; i++)
        p[i] = 0;
}
