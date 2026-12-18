/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int h08da06a4(char *) __asm__("FUN_08c57c08");
int k08da06a4(char *, int) __asm__("FUN_0809b520");
void m08da06a4(char *, int) __asm__("FUN_0809b566");
int f08da06a4(char *self) __asm__("FUN_08da06a4");
int f08da06a4(char *self)
{
    int r = h08da06a4(self + 432);
    char *s = self + 332;
    if (!k08da06a4(s, 0) && r)
        m08da06a4(s, 0);
    return r;
}

int h08fa8ff8(char *) __asm__("FUN_0809d088");
int k08fa8ff8(char *, int) __asm__("FUN_0809b520");
void m08fa8ff8(char *, int) __asm__("FUN_0809b566");
int f08fa8ff8(char *self) __asm__("FUN_08fa8ff8");
int f08fa8ff8(char *self)
{
    int r = h08fa8ff8(self + 432);
    char *s = self + 332;
    if (!k08fa8ff8(s, 0) && r)
        m08fa8ff8(s, 0);
    return r;
}
