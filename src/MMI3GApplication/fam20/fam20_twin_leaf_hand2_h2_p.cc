/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
extern char d_09d11b3c[];
int FUN_0804b36c(void *, int);
int FUN_08049e6c(void *, int);

int FUN_082acca4(int x) { return (FUN_0804b36c(d_09d11b3c, x) & x) != 0; }
int FUN_082accd0(int x) { return (FUN_08049e6c(d_09d11b3c, x) & x) != 0; }
}
