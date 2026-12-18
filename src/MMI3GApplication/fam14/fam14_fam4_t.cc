/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int a0805f730(int) __asm__("FUN_0805edd0");
void g0805f730(char *) __asm__("FUN_0805ee1c");
char *f0805f730() __asm__("FUN_0805f730");
char *f0805f730()
{
    char *p = (char *)a0805f730(40);
    if (p)
        g0805f730(p);
    return p;
}
