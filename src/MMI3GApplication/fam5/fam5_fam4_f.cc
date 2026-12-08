/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char o0873cbac[] __asm__("d_09cf6b50");
void g0873cbac(char *, char *) __asm__("FUN_08076648");
void f0873cbac(char *p) __asm__("FUN_0873cbac");
void f0873cbac(char *p)
{
    g0873cbac(o0873cbac, p);
}
