/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZdlPv=0x0807e414 */
void operator delete(void *);

extern char vt08903e70[] __asm__("d_096bd018");
char *g1_08903e70(char *) __asm__("FUN_08754f1c");
int g2_08903e70(char *) __asm__("FUN_08c5d4d0");
void g3_08903e70(char *, char *) __asm__("FUN_08c6e32c");
void g4_08903e70(char *, char *) __asm__("FUN_08c6f068");
void g5_08903e70(char *) __asm__("FUN_080b43a4");
void g6_08903e70(char *) __asm__("FUN_080753b4");
void d08903e70(char *self) __asm__("FUN_08903e70");
void d08903e70(char *self)
{
    char *(*f)(char *) = g1_08903e70;
    char *b = self + 20;
    *(char **)self = vt08903e70;
    *(char **)b = vt08903e70 + 52;
    char *t1 = *(char **)(self + 40);
    char *t2 = f(t1);
    g2_08903e70(t2);
    char *t4 = *(char **)(self + 40);
    char *t5 = f(t4);
    g3_08903e70(t5, b);
    char *t7 = *(char **)(self + 40);
    g4_08903e70(t7, b);
    g5_08903e70(b);
    g6_08903e70(self);
}

extern char vt08904938[] __asm__("d_096bd9ec");
char *g1_08904938(char *) __asm__("FUN_08754f30");
int g2_08904938(char *) __asm__("FUN_08c5d4d0");
void g3_08904938(char *, char *) __asm__("FUN_08c6e32c");
void g4_08904938(char *, char *) __asm__("FUN_08c6f068");
void g5_08904938(char *) __asm__("FUN_080b43a4");
void g6_08904938(char *) __asm__("FUN_080753b4");
void d08904938(char *self) __asm__("FUN_08904938");
void d08904938(char *self)
{
    char *(*f)(char *) = g1_08904938;
    char *b = self + 20;
    *(char **)self = vt08904938;
    *(char **)b = vt08904938 + 52;
    char *t1 = *(char **)(self + 40);
    char *t2 = f(t1);
    g2_08904938(t2);
    char *t4 = *(char **)(self + 40);
    char *t5 = f(t4);
    g3_08904938(t5, b);
    char *t7 = *(char **)(self + 40);
    g4_08904938(t7, b);
    g5_08904938(b);
    g6_08904938(self);
}


extern char vt0891b6c0[] __asm__("d_096cb064");
char *g1_0891b6c0(char *) __asm__("FUN_08754e18");
void g3_0891b6c0(char *, char *) __asm__("FUN_08c6e32c");
void g4_0891b6c0(char *, char *) __asm__("FUN_08c6f068");
void g5_0891b6c0(char *) __asm__("FUN_080b43a4");
void g6_0891b6c0(char *) __asm__("FUN_080753b4");
void h1_0891b6c0(char *, char *) __asm__("FUN_0876b750");
void h2_0891b6c0(const char *) __asm__("FUN_0876b6b0");
void h3_0891b6c0(char *) __asm__("FUN_0876c2a4");
extern const char s0891b6c0[] __asm__("s_096cb614");
void d0891b6c0(char *self) __asm__("FUN_0891b6c0");
void d0891b6c0(char *self)
{
    char *c = self + 36;
    *(char **)self = vt0891b6c0;
    *(char **)(self + 20) = vt0891b6c0 + 56;
    *(char **)c = vt0891b6c0 + 76;
    char *b = self + 20;
    char *t1 = *(char **)(self + 64);
    h1_0891b6c0(t1, c);
    h2_0891b6c0(s0891b6c0);
    char *t4 = *(char **)(self + 60);
    char *t5 = g1_0891b6c0(t4);
    g3_0891b6c0(t5, b);
    char *t7 = *(char **)(self + 60);
    g4_0891b6c0(t7, b);
    h3_0891b6c0(c);
    g5_0891b6c0(b);
    g6_0891b6c0(self);
}

