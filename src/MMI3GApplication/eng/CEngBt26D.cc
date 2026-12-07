/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt0890e424[] __asm__("d_096c2fe0");
extern char vt0890e424b[] __asm__("d_096c3018");
extern char vt0890e424c[] __asm__("d_096c302c");
extern const char str0890e424[] __asm__("s_096c4cac");
char *g1_0890e424(char *) __asm__("FUN_08754e7c");
void g3_0890e424(char *, char *) __asm__("FUN_08c6e32c");
void g4_0890e424(char *, char *) __asm__("FUN_08c6f068");
void g5_0890e424(char *, int) __asm__("FUN_0890e3e0");
void g6_0890e424(char *) __asm__("FUN_08094ab4");
void g7_0890e424() __asm__("FUN_0907955c");
void g8_0890e424(const char *) __asm__("FUN_0919370c");
void g9_0890e424(char *) __asm__("FUN_0835cd58");
void ga_0890e424(char *) __asm__("FUN_08905c74");
void gb_0890e424(char *) __asm__("FUN_0890e224");
void gc_0890e424(char *) __asm__("FUN_080857fc");
void gd_0890e424(char *) __asm__("FUN_080b43a4");
void ge_0890e424(char *) __asm__("FUN_080753b4");

void d0890e568(char *self) __asm__("FUN_0890e568");
void d0890e568(char *self)
{
    char *b = self + 20;
    *(char **)self = vt0890e424;
    *(char **)b = vt0890e424b;
    *(char **)(self + 36) = vt0890e424c;
    char *t = g1_0890e424(*(char **)(self + 56));
    g3_0890e424(t, b);
    g4_0890e424(*(char **)(self + 56), b);
    char **p = (char **)(self + 0x11c);
    for (int i = 0; i < 4; i++, p++) {
        if (*p) {
            g5_0890e424(self, i);
            char *o = *p;
            if (o) {
                g6_0890e424(o);
                operator delete(o);
            }
            *p = 0;
        }
    }
    g7_0890e424();
    if (*(char **)(self + 60))
        g8_0890e424(str0890e424);
    void (*f)(char *) = g9_0890e424;
    f(self + 0x104);
    f(self + 0xf4);
    f(self + 0xe4);
    ga_0890e424(self + 0xa8);
    gb_0890e424(self + 64);
    gc_0890e424(self + 36);
    gd_0890e424(b);
    ge_0890e424(self);
}
