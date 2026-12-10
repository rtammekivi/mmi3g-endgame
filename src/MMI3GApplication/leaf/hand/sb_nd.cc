/* asmtree-cflags: -gcc=3.4 -fno-delayed-branch -Os -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct S08c03ab4_a { int f0; int f4; short f8; char p10[2]; int f12; int f16; }; void FUN_08c03ab4(S08c03ab4_a *a, int b) { a->f4 = 0; a->f12 = 0; a->f16 = 0; a->f0 = b; a->f8 = 2; asm volatile("" :: "r"(a)); }
}
