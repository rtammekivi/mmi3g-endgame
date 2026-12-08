/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B08966408 { char b[-(-8)]; };
void c08966408(B08966408 *) __asm__("FUN_08962e90");
int g08966408(char *, B08966408 *) __asm__("FUN_08966394");
void d08966408(B08966408 *) __asm__("FUN_08962ea6");
int f08966408(char *self) __asm__("FUN_08966408");
int f08966408(char *self)
{
    B08966408 b;
    c08966408(&b);
    int r = g08966408(self, &b);
    d08966408(&b);
    return r;
}
