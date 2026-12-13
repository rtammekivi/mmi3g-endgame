/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
extern char vt85d101c0[] __asm__("d_0958b924");
extern char vt85d101c1[] __asm__("d_0958ba1c");
extern char vt85d101c2[] __asm__("d_0958bb20");
extern char vt85d101c3[] __asm__("d_0958bbac");

void m1274(char *p) __asm__("FUN_085d1274");
void m12c0(char *p) __asm__("FUN_085d12c0");
void m156c(char *p) __asm__("FUN_085d156c");
void base85d101c(char *p) __asm__("FUN_08f85688");
void d1_85d101c(char *self) __asm__("FUN_085d101c");

void d1_85d101c(char *self)
{
    *(char **)self = vt85d101c0;
    *(char **)(self + 20) = vt85d101c1;
    *(char **)(self + 0x154) = vt85d101c2;
    char *a = self + 0x194;
    *(char **)a = vt85d101c3;
    char *b = self + 0x198;
    m1274(b);
    m12c0(b);
    m156c(a);
    base85d101c(self);
}
