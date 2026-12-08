/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern char vt087031a8[] __asm__("d_095d6898");
void base087031a8(char *) __asm__("FUN_08095a84");
void f087031a8(char *self) __asm__("FUN_087031a8");
void f087031a8(char *self)
{
    *(char **)self = vt087031a8;
    *(char **)(self + 4) = vt087031a8 + 44;
    base087031a8(self);
}

extern char vt0874b920[] __asm__("d_095e05f0");
void base0874b920(char *) __asm__("FUN_09039f14");
void f0874b920(char *self) __asm__("FUN_0874b920");
void f0874b920(char *self)
{
    *(char **)self = vt0874b920;
    *(char **)(self + 16) = vt0874b920 + 76;
    base0874b920(self);
}
