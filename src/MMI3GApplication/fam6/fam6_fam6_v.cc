/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f089fb380(char *self) __asm__("FUN_089fb380");
int f089fb380(char *self)
{
    return *(int *)(self + 800);
}

int f089fb9bc(char *self) __asm__("FUN_089fb9bc");
int f089fb9bc(char *self)
{
    return *(int *)(self + 720);
}
