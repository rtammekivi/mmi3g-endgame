/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int h082a55b4() __asm__("FUN_082a4720");
int g082a55b4(int a, int b, int c, int d, int e) __asm__("FUN_082a554c");
void f082a55b4(int a, int b, int c, int d) __asm__("FUN_082a55b4");
void f082a55b4(int a, int b, int c, int d)
{
    g082a55b4(a, b, c, d, h082a55b4());
}

int h082a56c8() __asm__("FUN_082a4720");
int g082a56c8(int a, int b, int c, int d, int e) __asm__("FUN_082a5660");
void f082a56c8(int a, int b, int c, int d) __asm__("FUN_082a56c8");
void f082a56c8(int a, int b, int c, int d)
{
    g082a56c8(a, b, c, d, h082a56c8());
}
