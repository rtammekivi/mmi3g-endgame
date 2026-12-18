/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void *b0853e410(char *) __asm__("FUN_08c59114");
void u0853e410(void *, int) __asm__("FUN_08c59a58");
void s0853e410(char *) __asm__("FUN_0809cfb4");
void z0853e410(char *) __asm__("FUN_08186ef0");
extern char v0853e410[] __asm__("d_0955410c");
void f0853e410(char *self) __asm__("FUN_0853e410");
void f0853e410(char *self)
{
    register void (*sp)(char *) __asm__("r8") = s0853e410;
    __asm__("" : "+r"(sp));
    *(char **)self = v0853e410;
    void *r = b0853e410(self);
    u0853e410(r, *(int *)(self + 136));
    sp(self + 472);
    sp(self + 448);
    sp(self + 424);
    z0853e410(self);
}
