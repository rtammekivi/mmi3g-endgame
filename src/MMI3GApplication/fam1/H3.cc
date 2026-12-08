/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
void f08409e98(int *self) __asm__("FUN_08409e98");
void f08409e98(int *self) { int *o = (int *)self[1]; (*(void (**)(int *, const int &))(*o + 28))(o, 2); int *o2 = (int *)self[1]; (*(void (**)(int *, const int &))(*o2 + 24))(o2, 6); }
int g080641d0(int *, int *) __asm__("FUN_080641d0");
int *f084764a4(int *p, int *q) __asm__("FUN_084764a4");
int *f084764a4(int *p, int *q) { *p = *q; g080641d0(p + 1, q + 1); p[2] = q[2]; ((char *)p)[12] = ((char *)q)[12]; return p; }
int g08049910(int *, int *, int) __asm__("FUN_08049910");
int h0808aadc(int *, int *) __asm__("FUN_0808aadc");
int f08475620(int *p, int *q) __asm__("FUN_08475620");
int f08475620(int *p, int *q) { *p = *q; g08049910(p + 1, q + 1, 3); p[2] = q[2]; p[3] = q[3]; return h0808aadc(p + 4, q + 4); }
struct M084dd04c { short id; char pad[2]; char b; char pad2; short s6; short s8; char rest[2046]; };
void g084dcbf0(int, M084dd04c *) __asm__("FUN_084dcbf0");
void f084dd04c(int a, short x, short y) __asm__("FUN_084dd04c");
void f084dd04c(int a, short x, short y) { M084dd04c m; m.b = 4; m.s6 = x; m.s8 = y; m.id = 8; g084dcbf0(a, &m); }
struct M084df280 { short id; char pad[2]; char b; char pad2; short s6; char c8; char pad3; short s10; char rest[2044]; };
void g084dcbf0(int, M084df280 *) __asm__("FUN_084dcbf0");
void f084df280(int a, short x, char y, short z) __asm__("FUN_084df280");
void f084df280(int a, short x, char y, short z) { M084df280 m; m.b = 3; m.s6 = x; m.c8 = y; m.s10 = z; m.id = 10; g084dcbf0(a, &m); }

struct M084dd0b4 { short id; char pad[2]; char b; char pad2; short s6; char rest[2048]; };
void g084dcbf0(int, M084dd0b4 *) __asm__("FUN_084dcbf0");
void f084dd0b4(int a, short x, int c) __asm__("FUN_084dd0b4");
void f084dd0b4(int a, short x, int c) { M084dd0b4 m; m.b = c == 0; m.s6 = x; m.id = 6; g084dcbf0(a, &m); }
