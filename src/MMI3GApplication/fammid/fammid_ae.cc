/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g082acd64(int k) __asm__("FUN_08e82c70");
extern short v082acd64 __asm__("d_09cb7ba8");
int f082acd64() __asm__("FUN_082acd64");
int f082acd64()
{
    int r = g082acd64(6);
    if (v082acd64 == r)
        return 0;
    return 1;
}

int g082acdd0(int k) __asm__("FUN_08e82c70");
extern short v082acdd0 __asm__("d_09cb7ba6");
int f082acdd0() __asm__("FUN_082acdd0");
int f082acdd0()
{
    int r = g082acdd0(5);
    if (v082acdd0 == r)
        return 0;
    return 1;
}
