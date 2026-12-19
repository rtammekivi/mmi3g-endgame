/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f082f8174(int v) __asm__("FUN_082f8174");
int f082f8174(int v)
{
    int r;
    switch (v) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 0;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 2;
        break;
    default:
        r = -1;
        break;
    }
    return r;
}
