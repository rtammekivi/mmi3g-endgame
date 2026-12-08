/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void f08416314(int *self) __asm__("FUN_08416314");
void f08416314(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 32))(o, 0); int *o2 = (int *)self[1]; (*(void (**)(int *, const int &))(*o2 + 28))(o2, 2); int *o3 = (int *)self[1]; (*(void (**)(int *, const int &))(*o3 + 24))(o3, 2); }
void f08416490(int *self) __asm__("FUN_08416490");
void f08416490(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 36))(o, 0); int *o2 = (int *)self[1]; (*(void (**)(int *, const int &))(*o2 + 32))(o2, 4); int *o3 = (int *)self[1]; (*(void (**)(int *, const int &))(*o3 + 24))(o3, 4); }
int g080641d0(int *, int *) __asm__("FUN_080641d0");
int *f0846791c(int *p, int *q) __asm__("FUN_0846791c");
int *f0846791c(int *p, int *q) { if (p != q) { g080641d0(p + 1, q + 1); g080641d0(p + 2, q + 2); g080641d0(p + 3, q + 3); p[4] = q[4]; } return p; }

int g08445fda(int *, int *) __asm__("FUN_08445fda");
int f0844606c(int *a, int *b) __asm__("FUN_0844606c");
int f0844606c(int *a, int *b) { int r = 1; if (a != b) { r = g08445fda(a, b); if (r) { r = a[2] == b[2]; if (r) { r = a[3] == b[3]; if (r) r = a[4] == b[4]; } } } return r; }
