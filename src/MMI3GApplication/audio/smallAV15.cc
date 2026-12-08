/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
long long FUN_0907311a(long long *p) { return *p; }
long long FUN_09073316(long long *p) { return *p; }
extern char R998d7fc[] __asm__("d_0998d7fc");
extern char R998d810[] __asm__("d_0998d810");
extern char R998d6dc[] __asm__("d_0998d6dc");
char *FUN_09077c18(int a) { if (a == 1) return R998d7fc; if (a == 2) return R998d810; return R998d6dc; }
extern int R9a5cce8 __asm__("d_09a5cce8");
extern int R9a5cce4 __asm__("d_09a5cce4");
int T_FUN_090790dc(int, int) __asm__("FUN_090790dc");
int FUN_09079134(int a, int b) { return T_FUN_090790dc(a, b ? R9a5cce8 : R9a5cce4); }
char *FUN_09079504(char *a, unsigned b) { if (b > 14) return a; return a + b * 20; }
int FUN_0907b0a8(int *a, int *b) { if (a[0] == b[0] && a[1] == b[1]) return 1; return 0; }
int FUN_0907c51e(char *a, char *b) { signed char x = *a, y = *b; if (y == x && *(int *)(a + 4) == *(int *)(b + 4)) return 1; return 0; }
int F_FUN_0806d7e8(char *, char *) __asm__("FUN_0806d7e8");
int FUN_0907ca20(char *a, char *b) { if (*(int *)(a + 4) == *(int *)(b + 4) && *(int *)(a + 8) == *(int *)(b + 8) && F_FUN_0806d7e8(a, b) != 0) return 1; return 0; }
void FUN_0907d8b4(int **a, int **b) { int *t = *b; *a = t; if (t) t[12]++; }
int FUN_0907f470(int **a, int i) { int *o = *a; int r; if (o == 0 || i >= o[2]) r = 0; else r = ((int *)o[8])[i]; return r; }
int A_FUN_080641d0(char *) __asm__("FUN_080641d0");
void A_FUN_09075eb4(char *, char *, char *) __asm__("FUN_09075eb4");
void FUN_09075ffc(char *p, int, short s) { A_FUN_080641d0(p + 12); *(short *)(p + 4) = s; A_FUN_09075eb4(p + 4, p + 8, p + 12); }
int A_FUN_090782f8(char *, char *) __asm__("FUN_090782f8");
int FUN_09078324(char *a, char *b) { int r = 0; if (*(int *)a == *(int *)b && *(int *)(a + 4) == *(int *)(b + 4) && A_FUN_090782f8(a + 8, b + 8)) r = 1; return r; }
void *NW_FUN_0807e738(unsigned) __asm__("FUN_0807e738");
void C_FUN_0907980c(void *) __asm__("FUN_0907980c");
extern char *G9a5ccec __asm__("d_09a5ccec");
char *FUN_0907a2d4() { if (!G9a5ccec) { char *p = (char *)NW_FUN_0807e738(300); if (p) C_FUN_0907980c(p); G9a5ccec = p; } return G9a5ccec; }
int T_FUN_080786c8(int, char *, int, int, int) __asm__("FUN_080786c8");
extern char R998de30[] __asm__("d_0998de30");
int FUN_0907a318(int *a, int b) { T_FUN_080786c8(b, R998de30, a[0], a[1] + 17, a[2] + 17); return b; }
int FUN_0907cf00(char *a, char *b) { if (F_FUN_0806d7e8(a, b) && (*(int *)(a + 4) & 0xff0000ff) == (*(int *)(b + 4) & 0xff0000ff)) return 1; return 0; }
void F_FUN_0907e630(int **, int, int) __asm__("FUN_0907e630");
int **FUN_0907e7c8(int **a, int **b) { if (a != b) { F_FUN_0907e630(a, 1, 0); int *t = *b; *a = t; if (t) t[12]++; } return a; }
void F_FUN_08078b38(char *, char *) __asm__("FUN_08078b38");
struct S090c049c { int a; short b; char c; int d; char e[12]; };
void FUN_090c049c(S090c049c *a, S090c049c *b) { a->a = b->a; a->b = b->b; a->c = b->c; a->d = b->d; F_FUN_08078b38((char *)a + 12, (char *)b + 12); }
int FUN_090736c0(int *a, int *b) { if (a[1] == b[1] && F_FUN_0806d7e8((char *)a, (char *)b) && a[2] == b[2] && a[3] == b[3]) return 1; return 0; }
int F_FUN_08049910(char *, char *, int) __asm__("FUN_08049910");
void F_FUN_0808aadc(char *, char *) __asm__("FUN_0808aadc");
void FUN_0907d570(char *a, char *b) { *(int *)a = *(int *)b; F_FUN_08049910(a + 4, b + 4, 3); *(int *)(a + 8) = *(int *)(b + 8); *(int *)(a + 12) = *(int *)(b + 12); F_FUN_0808aadc(a + 16, b + 16); }
int F_FUN_08474554(char *, char *) __asm__("FUN_08474554");
int FUN_0907d4d0(char *a, char *b) { int r = 0; if (*(int *)a == *(int *)b && (*(int *)(a + 4) & 0xffffff) == (*(int *)(b + 4) & 0xffffff) && *(int *)(a + 8) == *(int *)(b + 8) && *(int *)(a + 12) == *(int *)(b + 12) && F_FUN_08474554(a + 16, b + 16)) r = 1; return r; }
int F_FUN_085cc4c4(char *, char *) __asm__("FUN_085cc4c4");
int FUN_09061a20(char *a, char *b) { int r = 0; if (F_FUN_085cc4c4(a, b) && *(int *)(a + 16) == *(int *)(b + 16) && *(int *)(a + 20) == *(int *)(b + 20)) r = 1; return r; }
}
