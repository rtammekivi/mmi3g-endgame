/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
void g08f6c718(int *) __asm__("FUN_08f6c718");
int h08f6c77c(int *, int *) __asm__("FUN_08f6c77c");
void f08443640(int *p, int *q) __asm__("FUN_08443640");
void f08443640(int *p, int *q) { g08f6c718(p + 1); *p = *q; h08f6c77c(p + 1, q + 1); }

void g08445f9c(int, int) __asm__("FUN_08445f9c");
int h08448b5c(int, int) __asm__("FUN_08448b5c");
void f08448c8c(int self, int b) __asm__("FUN_08448c8c");
void f08448c8c(int self, int b) { g08445f9c(self + 4, b); int *const &q = *(int *const *)&(int *const &)(int *)(self + 92); *q = (int)vt9a31390; h08448b5c(b, self); }
