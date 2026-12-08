/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
static inline void putL(char *p, const int &v) { *(int *)p = v; }
struct P08711e2c {
    char m_0[16];
    int m_16;
};
char *n08711e2c(P08711e2c *, int) __asm__("FUN_08711134");
int a08711e2c(char *, const void *) __asm__("FUN_080641d0");
void s08711e2c(P08711e2c *, char *) __asm__("FUN_08093164");
void f08711e2c(P08711e2c *self, const void *b, int c) __asm__("FUN_08711e2c");
void f08711e2c(P08711e2c *self, const void *b, int c)
{
    char *m = n08711e2c(self, 44);
    char *body = m + 56;
    a08711e2c(body + 868, b);
    putL(body + 872, c);
    s08711e2c(self, m);
}

struct P087124c4 {
    char m_0[16];
    int m_16;
};
char *n087124c4(P087124c4 *, int) __asm__("FUN_08711134");
int a087124c4(char *, const void *) __asm__("FUN_080641d0");
void s087124c4(P087124c4 *, char *) __asm__("FUN_08093164");
void f087124c4(P087124c4 *self, const void *b, int c) __asm__("FUN_087124c4");
void f087124c4(P087124c4 *self, const void *b, int c)
{
    char *m = n087124c4(self, 82);
    char *body = m + 56;
    a087124c4(body + 1364, b);
    putL(body + 1368, c);
    s087124c4(self, m);
}

struct P08712520 {
    char m_0[16];
    int m_16;
};
char *n08712520(P08712520 *, int) __asm__("FUN_08711134");
int a08712520(char *, const void *) __asm__("FUN_080641d0");
void s08712520(P08712520 *, char *) __asm__("FUN_08093164");
void f08712520(P08712520 *self, const void *b, int c) __asm__("FUN_08712520");
void f08712520(P08712520 *self, const void *b, int c)
{
    char *m = n08712520(self, 83);
    char *body = m + 56;
    a08712520(body + 1364, b);
    putL(body + 1368, c);
    s08712520(self, m);
}

struct P08713460 {
    char m_0[16];
    int m_16;
};
char *n08713460(P08713460 *, int) __asm__("FUN_08711134");
int a08713460(char *, const void *) __asm__("FUN_0856acd0");
void s08713460(P08713460 *, char *) __asm__("FUN_08093164");
void f08713460(P08713460 *self, const void *b, int c) __asm__("FUN_08713460");
void f08713460(P08713460 *self, const void *b, int c)
{
    char *m = n08713460(self, 59);
    char *body = m + 56;
    a08713460(body + 140, b);
    putL(body + 960, c);
    s08713460(self, m);
}
