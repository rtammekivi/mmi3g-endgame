/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char vt9a31390[] __asm__("d_09a31390");
extern char vt952ea5c[] __asm__("d_0952ea5c");
extern const char s09505808[] __asm__("s_09505808");
void assert2(int, const char *) __asm__("FUN_08084d14");
void f084a7360(int *p) __asm__("FUN_084a7360");
void f084a7360(int *p) { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; }
void f0848ef10(int *p) __asm__("FUN_0848ef10");
void f0848ef10(int *p) { int v = (int)vt9a31390; p[0] = v; p[1] = v; p[3] = v; p[4] = v; }
void f08445cec(int *p) __asm__("FUN_08445cec");
void f08445cec(int *p) { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = (int)vt9a31390; }
void f0845fd56(int *p) __asm__("FUN_0845fd56");
void f0845fd56(int *p) { *(long long *)p = 0; p[2] = 0; p[3] = 0; }
void f08456f0c(int *p) __asm__("FUN_08456f0c");
void f08456f0c(int *p) { p[0] = (int)vt9a31390; p[1] = (int)vt9a31390; }
void f084a8434(int *p) __asm__("FUN_084a8434");
void f084a8434(int *p) { p[0] = (int)vt952ea5c; }
int g084412d4(int, int, int, int) __asm__("FUN_084412d4");
int f08441760(int a, int b, int c, int d) __asm__("FUN_08441760");
int f08441760(int a, int b, int c, int d) { return g084412d4(a, b, c, d); }
int f084fd088(void) __asm__("FUN_084fd088");
int f084fd088(void) { return 199; }
void f08416b2c(int *p, int a, int b, int c, int d) __asm__("FUN_08416b2c");
void f08416b2c(int *p, int a, int b, int c, int d) { p[2] = b; p[3] = a; p[4] = c; p[5] = d; }
void f08474994(int *p) __asm__("FUN_08474994");
void f08474994(int *p) { int v = (int)vt9a31390; p[0] = v; p[4] = v; p[5] = v; p[6] = v; p[7] = v; }
void g084384ec(int, int) __asm__("FUN_084384ec");
void f08438504(int a, int b, int *c) __asm__("FUN_08438504");
void f08438504(int a, int b, int *c) { g084384ec(a, b); *(int *)(a + 8) = *c; }
void g08438564(int, int) __asm__("FUN_08438564");
void f0843857c(int a, int b, int *c) __asm__("FUN_0843857c");
void f0843857c(int a, int b, int *c) { g08438564(a, b); *(int *)(a + 4) = *c; }
struct Q8 { long long a; int b, c, d, e, f, g; };
void f0845fbe8(Q8 *p) __asm__("FUN_0845fbe8");
void f0845fbe8(Q8 *p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; p->e = 0; p->f = 0; p->g = 0; }
void g0807e79c(int) __asm__("FUN_0807e79c");
void f084aae90(int *p) __asm__("FUN_084aae90");
void f084aae90(int *p) { if (p[2]) g0807e79c(p[2]); p[2] = 0; }
void f08400f88(int *p, int a) __asm__("FUN_08400f88");
void f08400f88(int *p, int a) { if (p[1] && a != p[1]) assert2(121, s09505808); else p[1] = a; }
int g08f6cf30(int *, int *) __asm__("FUN_08f6cf30");
int *f08445f48(int *p, int *q) __asm__("FUN_08445f48");
int *f08445f48(int *p, int *q) { if (q != p) { *p = *q; g08f6cf30(p + 1, q + 1); } return p; }
struct S08474888 { int a; char b; int c; };
void f08474888(S08474888 *p) __asm__("FUN_08474888");
void f08474888(S08474888 *p) { p->a = 255; p->b = 0; p->c = 255; }
