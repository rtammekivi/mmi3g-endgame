/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vt08972cd4[] __asm__("d_096f18d8");
void base08972cd4(int *p) __asm__("FUN_08972cb0");
void init08972cd4(int *p) __asm__("FUN_08972b04");

void f08972cd4(int *p, int a) __asm__("FUN_08972cd4");

void f08972cd4(int *p, int a)
{
    base08972cd4(p);
    int six = 6;
    p[0] = (int)vt08972cd4;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    p[16] = 0;
    p[5] = 1;
    p[7] = 3;
    p[4] = a;
    p[12] = six;
    p[6] = six;
    p[8] = six;
    p[9] = six;
    p[10] = six;
    p[11] = six;
    init08972cd4(p);
}
