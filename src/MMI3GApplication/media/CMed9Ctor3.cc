/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Arg0879a53c {
    int m_0;
    int m_4;
};
extern const char s0879a53c[] __asm__("s_095fe370");
extern const char vt0879a53ca[] __asm__("d_095fdcb0");
extern const char vt0879a53cb[] __asm__("d_095fdd4c");
extern const char vt0879a53cc[] __asm__("d_095fdd8c");
extern const char vt0879a53cd[] __asm__("d_095fdda0");
void base0879a53c(void *self, int a, char *c, int d, int e, const char *s) __asm__("FUN_087c1614");
char *find0879a53c(char *p) __asm__("FUN_087b7798");
int get0879a53ca(char *p) __asm__("FUN_087b77a8");
int get0879a53cb(char *p) __asm__("FUN_087b77c8");
void init0879a53c(char *p, char *q, int a, int b) __asm__("FUN_087d5cfc");
void f0879a53c(char *self, int a, char *c) __asm__("FUN_0879a53c");

void f0879a53c(char *self, int a, char *c)
{
    base0879a53c(self, a, c, 0, 5, s0879a53c);
    *(const char **)self = vt0879a53ca;
    *(const char **)(self + 4) = vt0879a53cb;
    *(const char **)(self + 8) = vt0879a53cc;
    *(const char **)(self + 24) = vt0879a53cd;
    char *sub = self + 0x6a0;
    char *p = find0879a53c(self);
    char *q = p ? p + 4 : 0;
    init0879a53c(sub, q, get0879a53ca(c), get0879a53cb(c));
    *(char **)(self + 0x304) = self + 0x6a0;
}
