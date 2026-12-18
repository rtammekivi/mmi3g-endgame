/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt0807c9b8[] __asm__("d_093d5830");
void base0807c9b8(char *) __asm__("FUN_08095a84");
void f0807c9b8(char *self) __asm__("FUN_0807c9b8");
void f0807c9b8(char *self)
{
    *(char **)self = vt0807c9b8;
    *(char **)(self + 4) = vt0807c9b8 + 44;
    base0807c9b8(self);
}

extern char vt083cd8d4[] __asm__("d_094f6918");
void base083cd8d4(char *) __asm__("FUN_084490e0");
void f083cd8d4(char *self) __asm__("FUN_083cd8d4");
void f083cd8d4(char *self)
{
    *(char **)self = vt083cd8d4;
    *(char **)(self + 16) = vt083cd8d4 + 108;
    base083cd8d4(self);
}
