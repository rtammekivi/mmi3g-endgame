/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int g0806d7e8(int *, int *) __asm__("FUN_0806d7e8");
int f08469b04(int *a, int *b) __asm__("FUN_08469b04");
int f08469b04(int *a, int *b)
{
    int r = 0;
    if (g0806d7e8(a, b) && g0806d7e8(a + 1, b + 1) && g0806d7e8(a + 2, b + 2))
        r = 1;
    return r;
}
