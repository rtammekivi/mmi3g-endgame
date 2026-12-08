/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char v0868dc10[] __asm__("d_095bdff8");
void g0868dc10(char *) __asm__("FUN_0868db8c");
void f0868dc10(char *p) __asm__("FUN_0868dc10");
void f0868dc10(char *p)
{
    *(char **)p = v0868dc10;
    g0868dc10(p + 4);
}

extern char v0868f714[] __asm__("d_095be0ec");
void g0868f714(char *) __asm__("FUN_0868f690");
void f0868f714(char *p) __asm__("FUN_0868f714");
void f0868f714(char *p)
{
    *(char **)p = v0868f714;
    g0868f714(p + 4);
}
