/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
char *h085bdda0(char *, unsigned) __asm__("FUN_085bdd68");
int g085bdda0(char *, char *) __asm__("FUN_085c015c");
int f085bdda0(char *self, char *out, unsigned *idx) __asm__("FUN_085bdda0");
int f085bdda0(char *self, char *out, unsigned *idx)
{
    char *l = self + 300;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bdda0(l, n);
    g085bdda0(out, p);
    return 1;
}
char *h085bde14(char *, unsigned) __asm__("FUN_085bdddc");
int g085bde14(char *, char *) __asm__("FUN_085c015c");
int f085bde14(char *self, char *out, unsigned *idx) __asm__("FUN_085bde14");
int f085bde14(char *self, char *out, unsigned *idx)
{
    char *l = self + 300;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bde14(l, n);
    g085bde14(p, out);
    return 1;
}
char *h085bde8c(char *, unsigned) __asm__("FUN_085bde50");
int g085bde8c(char *, char *) __asm__("FUN_085bfe68");
int f085bde8c(char *self, char *out, unsigned *idx) __asm__("FUN_085bde8c");
int f085bde8c(char *self, char *out, unsigned *idx)
{
    char *l = self + 148;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bde8c(l, n);
    g085bde8c(out, p);
    return 1;
}
char *h085bdf04(char *, unsigned) __asm__("FUN_085bdec8");
int g085bdf04(char *, char *) __asm__("FUN_085bfe68");
int f085bdf04(char *self, char *out, unsigned *idx) __asm__("FUN_085bdf04");
int f085bdf04(char *self, char *out, unsigned *idx)
{
    char *l = self + 148;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bdf04(l, n);
    g085bdf04(p, out);
    return 1;
}
char *h085be058(char *, unsigned) __asm__("FUN_085be020");
int g085be058(char *, char *) __asm__("FUN_085bd260");
int f085be058(char *self, char *out, unsigned *idx) __asm__("FUN_085be058");
int f085be058(char *self, char *out, unsigned *idx)
{
    int r = 0;
    char *l = self + 56;
    unsigned n = *idx;
    if (n < *(unsigned *)l) {
        char *p = h085be058(l, n);
        g085be058(out, p);
        r = 1;
    }
    return r;
}
char *h085be0cc(char *, unsigned) __asm__("FUN_085be094");
int g085be0cc(char *, char *) __asm__("FUN_085bd260");
int f085be0cc(char *self, char *out, unsigned *idx) __asm__("FUN_085be0cc");
int f085be0cc(char *self, char *out, unsigned *idx)
{
    int r = 0;
    char *l = self + 56;
    unsigned n = *idx;
    if (n < *(unsigned *)l) {
        char *p = h085be0cc(l, n);
        g085be0cc(p, out);
        r = 1;
    }
    return r;
}
char *h085bdf78(char *, unsigned) __asm__("FUN_085bdf40");
int g085bdf78(char *, char *) __asm__("FUN_085bf580");
int f085bdf78(char *self, char *out, unsigned *idx) __asm__("FUN_085bdf78");
int f085bdf78(char *self, char *out, unsigned *idx)
{
    char *l = self + 88;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bdf78(l, n);
    g085bdf78(out, p);
    return 1;
}
char *h085bdfe8(char *, unsigned) __asm__("FUN_085bdfb0");
int g085bdfe8(char *, char *) __asm__("FUN_085bf580");
int f085bdfe8(char *self, char *out, unsigned *idx) __asm__("FUN_085bdfe8");
int f085bdfe8(char *self, char *out, unsigned *idx)
{
    char *l = self + 88;
    unsigned n = *idx;
    if (n >= *(unsigned *)l)
        return 0;
    char *p = h085bdfe8(l, n);
    g085bdfe8(p, out);
    return 1;
}
struct Base0856ab48 {
    char pad[64];
    Base0856ab48 &operator=(const Base0856ab48 &) __asm__("FUN_085655c4");
};
struct T0856ab48 {
    int pad[10];
    struct { int a, b; } ab;
    int c;
};
struct D0856ab48 : Base0856ab48 {
    T0856ab48 t;
    D0856ab48 &operator=(const D0856ab48 &o) __asm__("FUN_0856ab48");
};
D0856ab48 &D0856ab48::operator=(const D0856ab48 &o)
{
    Base0856ab48::operator=(o);
    t.ab = o.t.ab;
    t.c = o.t.c;
    return *this;
}
