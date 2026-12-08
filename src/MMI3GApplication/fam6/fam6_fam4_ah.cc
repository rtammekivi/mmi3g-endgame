/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g08872674(char *) __asm__("FUN_0809d088");
void h08872674(char *, int) __asm__("FUN_0809b566");
int f08872674(char *self) __asm__("FUN_08872674");
int f08872674(char *self)
{
    int r = g08872674(self + 448);
    if (r)
        h08872674(self + 376, 1);
    return r;
}
