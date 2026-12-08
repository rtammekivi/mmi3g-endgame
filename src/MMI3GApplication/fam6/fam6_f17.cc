/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void a08931e98(char *x, char *y) __asm__("FUN_09080ca8");
void b08931e98(char *x, char *y) __asm__("FUN_0852bd58");
void f08931e98(char *self) __asm__("FUN_08931e98");
void f08931e98(char *self)
{
    char *p = self + 124;
    a08931e98(*(char **)(p + 8), self + 100);
    b08931e98(*(char **)(p + 12), self + 116);
}
