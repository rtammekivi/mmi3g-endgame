/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
extern char vt083661c0[] __asm__("d_09494b38");
extern char *inst083661c0 __asm__("d_09a33538");
void base083661c0(char *p) __asm__("FUN_083932ec");

void d1083661c0(char *self) __asm__("FUN_083661c0");
void d1083661c0(char *self)
{
    *(char **)self = vt083661c0;
    inst083661c0 = 0;
    *(int *)(self + 408) = 0;
    base083661c0(self);
}
