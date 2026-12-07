/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void *ms804b7cc(void *p, int v, unsigned n) __asm__("FUN_0804b7cc");

void f0879d568(int *p) __asm__("FUN_0879d568");
void f0879d568(int *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    ms804b7cc(p + 3, 0, 24);
}
