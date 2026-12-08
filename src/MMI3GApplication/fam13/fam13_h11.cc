/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void c108708a3c(char *) __asm__("FUN_087078f4");
void c208708a3c(char *) __asm__("FUN_0870794e");
int a08708a3c(char *, const char *) __asm__("FUN_0870790a");
int b08708a3c(char *, const char *) __asm__("FUN_08707966");
void f08708a3c(char *self, const char *o) __asm__("FUN_08708a3c");
void f08708a3c(char *self, const char *o)
{
    c108708a3c(self);
    c208708a3c(self + 12);
    a08708a3c(self, o);
    b08708a3c(self + 12, o + 12);
}
