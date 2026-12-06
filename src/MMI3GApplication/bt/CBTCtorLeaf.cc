/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
void P08492e58(int) __asm__("FUN_08492e58");
void P084864d8(int) __asm__("FUN_084864d8");
void P0807e414(int) __asm__("FUN_0807e414");
void P0806f134(int, int, int) __asm__("FUN_0806f134");

void FUN_0849302c(int a) { P08492e58(a); *(int *)a = 0x95244ac; }
void FUN_0849330c(int a) { P08492e58(a); *(int *)a = 0x95244dc; }
void FUN_08493114(int a, int b, int c) { P08492e58(a); *(int *)(a + 24) = c; *(int *)a = 0x95244bc; }
void FUN_08493210(int a, int b, int c) { P08492e58(a); *(int *)(a + 24) = c; *(int *)a = 0x95244cc; }
void FUN_08492f20(int a, int b, int c, int d) { P08492e58(a); *(int *)(a + 24) = c; *(int *)a = 0x952448c; *(int *)(a + 28) = d; }
void FUN_0848f36c(int a) { *(int *)a = 0x952447c; P084864d8(a); P0807e414(a); }
void FUN_084bc100(int a) { *(int *)a = 0x9537500; P084864d8(a); P0807e414(a); }
void FUN_0848dae8(int a) {
    P0806f134(a, 0x9523c70, 22);
    *(int *)a = 0x9523c00;
    int b = a + 64;
    *(int *)(b + 52) = 0;
    *(int *)(b + 56) = 0;
}
}
