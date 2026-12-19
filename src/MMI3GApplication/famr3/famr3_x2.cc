/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void g1086c304c(char *, int, int, int) __asm__("FUN_08094130");
char *g2086c304c(char *, int) __asm__("FUN_086c2d6c");
void g4086c304c(char *, char *) __asm__("FUN_08093164");
int f086c304c(char *self, int a, short s) __asm__("FUN_086c304c");
int f086c304c(char *self, int a, short s)
{
    short v[2];
    *v = s;
    g1086c304c(self, -2147483643, ++*(int *)(self + 16), a);
    char *o = g2086c304c(self, 8);
    *(short *)(o + 76) = *v;
    *(int *)(o + 52) = *(int *)(self + 16);
    g4086c304c(self, o);
    return *(int *)(self + 16);
}
