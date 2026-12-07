/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

void base083a6ab4(void *p) __asm__("FUN_083a6ab4");
extern char vt083a625c[] __asm__("d_094eb0ac");
void ctor083a625c(char *self, int a, int b, int c, int d, int e) __asm__("FUN_083a625c");

void ctor083a625c(char *self, int a, int b, int c, int d, int e)
{
    base083a6ab4(self);
    *(char **)self = vt083a625c;
    *(int *)(self + 12) = c;
    *(int *)(self + 16) = b;
    *(int *)(self + 20) = d;
    *(int *)(self + 24) = e;
}
