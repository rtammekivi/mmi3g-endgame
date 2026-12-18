/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08312264 { char b[-(-12)]; };
void c08312264(B08312264 *) __asm__("FUN_08309b30");
int g08312264(char *, B08312264 *) __asm__("FUN_083121f0");
void d08312264(B08312264 *) __asm__("FUN_08309b4c");
int f08312264(char *self) __asm__("FUN_08312264");
int f08312264(char *self)
{
    B08312264 b;
    c08312264(&b);
    int r = g08312264(self, &b);
    d08312264(&b);
    return r;
}
