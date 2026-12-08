/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
int g08478014(int, int) __asm__("FUN_08478014");
int h08093164(int, int) __asm__("FUN_08093164");
int f084781e8(int self, char *a) __asm__("FUN_084781e8");
int f084781e8(int self, char *a) { int p = g08478014(self, 6); *(char *)(p + 104) = *a; return h08093164(self, p); }
int g080641d0(int *, int *) __asm__("FUN_080641d0");
int *f08445d0c(int *p, int *q) __asm__("FUN_08445d0c");
int *f08445d0c(int *p, int *q) { if (q != p) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; g080641d0(p + 3, q + 3); } return p; }
void g08436d80(int *) __asm__("FUN_08436d80");
void h084387b4(int, int, int *) __asm__("FUN_084387b4");
void f08438830(int self) __asm__("FUN_08438830");
void f08438830(int self) { int v; g08436d80(&v); h084387b4(self, 0, &v); }
void g08078040(int *) __asm__("FUN_08078040");
void h084085bc(int, int *) __asm__("FUN_084085bc");
void k08077774(int *) __asm__("FUN_08077774");
void f08408978(int self) __asm__("FUN_08408978");
void f08408978(int self) { int v; g08078040(&v); h084085bc(self, &v); k08077774(&v); }
struct M084dd084 { short id; char pad[2]; char b; char rest[2051]; };
void g084dcbf0(int, M084dd084 *) __asm__("FUN_084dcbf0");
void f084dd084(int a) __asm__("FUN_084dd084");
void f084dd084(int a) { M084dd084 m; m.b = 2; m.id = 6; g084dcbf0(a, &m); }

void g0841656a(int *) __asm__("FUN_0841656a");
void f08409e68(int *self) __asm__("FUN_08409e68");
void f08409e68(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 28))(o, 2); g0841656a(self); }
void f084165a2(int *self) __asm__("FUN_084165a2");
void f084165a2(int *self) { (*(void (**)(int *))(*self + 124))(self); int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 24))(o, 6); }
struct S2 { int x, y; };
int g0845eb80(int, int) __asm__("FUN_0845eb80");
int h08093164(int, int) __asm__("FUN_08093164");
int f0845ebd0(int self, S2 *a) __asm__("FUN_0845ebd0");
int f0845ebd0(int self, S2 *a) { int p = g0845eb80(self, 0); *(S2 *)(p + 56) = *a; return h08093164(self, p); }
struct S2b { int x, y; };
int g08465b80(int, int) __asm__("FUN_08465b80");
int h08093164(int, int) __asm__("FUN_08093164");
int f08465bd4(int self, S2b *a) __asm__("FUN_08465bd4");
int f08465bd4(int self, S2b *a) { int p = g08465b80(self, 0); *(S2b *)(p + 56) = *a; return h08093164(self, p); }

void g084298e4(int *) __asm__("FUN_084298e4");
int h0847acac(int *, int *) __asm__("FUN_0847acac");
void f0847b2c0(int *p, int *q) __asm__("FUN_0847b2c0");
void f0847b2c0(int *p, int *q) { g084298e4(p); h0847acac(p, q); p[4] = q[4]; p[5] = q[5]; }
