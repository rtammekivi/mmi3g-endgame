/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-defer-pop */

extern const char d087a4de8a[] __asm__("d_09603924");
extern const char d087a4de8b[] __asm__("d_096039c0");
extern const char d087a4de8c[] __asm__("d_09603a00");
extern const char d087a4de8d[] __asm__("d_09603a14");
extern const char s087a4de8[] __asm__("d_096138a4");
void base087a4de8(void *self, int a, const int &one, int z, int n, const char *s) __asm__("FUN_087c1614");
void f087a4de8(char *self, int a, int b) __asm__("FUN_087a4de8");

void f087a4de8(char *self, int a, int b)
{
    base087a4de8(self, a, 1, 0, 8, s087a4de8);
    *(const char **)self = d087a4de8a;
    *(const char **)(self + 4) = d087a4de8b;
    *(const char **)(self + 8) = d087a4de8c;
    *(const char **)(self + 24) = d087a4de8d;
    *(int *)(self + 0x6a0) = b;
}
