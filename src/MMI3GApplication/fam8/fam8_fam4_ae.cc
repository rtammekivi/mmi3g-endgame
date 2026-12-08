/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct B085ebde8 { char b[-(-24)]; };
void c085ebde8(B085ebde8 *) __asm__("FUN_085e7624");
int g085ebde8(char *, B085ebde8 *) __asm__("FUN_085ebd74");
void d085ebde8(B085ebde8 *) __asm__("FUN_085e73f0");
int f085ebde8(char *self) __asm__("FUN_085ebde8");
int f085ebde8(char *self)
{
    B085ebde8 b;
    c085ebde8(&b);
    int r = g085ebde8(self, &b);
    d085ebde8(&b);
    return r;
}
