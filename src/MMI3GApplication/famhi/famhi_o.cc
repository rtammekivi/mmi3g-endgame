/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9X0904768cC1Eii=0x0904b9fc _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X0904768c {
    X0904768c(int c, int b);
    char m[36];
};
void reg0904768c(void *, X0904768c *) __asm__("FUN_09047328");
void f0904768c(void *a, int b, int c) __asm__("FUN_0904768c");
void f0904768c(void *a, int b, int c)
{
    if (b)
        reg0904768c(a, new X0904768c(c, b));
}
