/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern char vt0853fee0[] __asm__("d_09554438");
int f0853fe8c() __asm__("FUN_0853fe8c");
void b0853fee0(char *, int, int, int, int, int, char *) __asm__("FUN_080936c8");
void s0853fee0(char *) __asm__("FUN_08f514c0");
void g0853fee0(char *s, int a, int b) __asm__("FUN_0853fee0");
void g0853fee0(char *s, int a, int b)
{
    b0853fee0(s, a, b, 4, f0853fe8c(), 0, s + 100);
    *(char **)s = vt0853fee0;
    s0853fee0(s + 104);
}
