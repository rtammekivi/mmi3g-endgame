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

extern char v0a60c0[] __asm__("d_095fdcb0");
extern char v0a60c1[] __asm__("d_095fdd4c");
extern char v0a60c2[] __asm__("d_095fdd8c");
extern char v0a60c3[] __asm__("d_095fdda0");
void h87d5d20(void *p) __asm__("FUN_087d5d20");
void h87c1028(void *p) __asm__("FUN_087c1028");

void f0879a60c(int *p) __asm__("FUN_0879a60c");
void f0879a60c(int *p)
{
    p[0] = (int)v0a60c0;
    p[1] = (int)v0a60c1;
    p[2] = (int)v0a60c2;
    p[6] = (int)v0a60c3;
    h87d5d20((char *)p + 0x6a0);
    h87c1028(p);
}
