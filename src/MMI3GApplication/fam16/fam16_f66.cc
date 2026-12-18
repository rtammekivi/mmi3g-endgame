/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *g0885b3d4(char *, unsigned char) __asm__("FUN_0809d088");
void h0885b3d4(char *, int) __asm__("FUN_0809b566");
char *f0885b3d4(char *self, int v) __asm__("FUN_0885b3d4");
char *f0885b3d4(char *self, int v)
{
    char *r = g0885b3d4(self + 424, v);
    if (r)
        h0885b3d4(self + 376, 0);
    return r;
}

char *g0885b418(char *, unsigned char) __asm__("FUN_0809d088");
void h0885b418(char *, int) __asm__("FUN_0809b566");
char *f0885b418(char *self, int v) __asm__("FUN_0885b418");
char *f0885b418(char *self, int v)
{
    char *r = g0885b418(self + 448, v);
    if (r)
        h0885b418(self + 376, 1);
    return r;
}
