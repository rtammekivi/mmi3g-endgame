/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern int vt[] __asm__("d_0951a838");
void base(char *, int, int, int) __asm__("FUN_08c6ed74");
void c1(char *) __asm__("FUN_0843e898");
void c2(char *) __asm__("FUN_0843ebc8");
void c3(char *) __asm__("FUN_0843f02c");
void c4(char *, int) __asm__("FUN_0843f3ac");
void f0843f488(char *self, unsigned short a, int b) __asm__("FUN_0843f488");
void f0843f488(char *self, unsigned short a, int b)
{
    base(self, a >> 8, a & 0xff, b);
    *(int *)self = (int)vt;
    c1(self + 92);
    c2(self + 0x23c);
    c3(self + 0x4ac);
    c4(self, 0xff);
}
