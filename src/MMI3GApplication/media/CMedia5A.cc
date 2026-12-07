/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */


void h0457404(int *a, const int *s) __asm__("FUN_08457404");
void f0879078c(int *a, const int *s) __asm__("FUN_0879078c");
void f0879078c(int *a, const int *s)
{
    *a = *s;
    h0457404(a + 1, s + 1);
}

int f08793b1c(char *p) __asm__("FUN_08793b1c");
int f08793b1c(char *p)
{
    return *(int *)(p + 68);
}

template <int N> struct E { char d[N]; };
template <int N> struct L { int c; int cap; E<N> *d; E<N> dflt; };
int hbListCheckIndex(const void *, int, int) __asm__("FUN_080849dc");
E<40> *f08777d00(L<40> *l, int i) __asm__("FUN_08777d00");
E<40> *f08777d00(L<40> *l, int i) { if (hbListCheckIndex(l, i, 872)) return &l->d[i]; return &l->dflt; }

struct P2 { int a, b; };
struct V {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual int s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    int m_4, m_8, m_c, m_10; P2 m_14; int m_1c;
};

void f087938f8(V *self, int *p) __asm__("FUN_087938f8");
void f087938f8(V *self, int *p)
{
    if (!self->s15()) {
        self->s23();
        self->m_14 = *(P2 *)p;
    }
}


long long f0879cde4(int v) __asm__("FUN_0879cde4");
long long f0879cde4(int v)
{
    long long r;
    switch (v) {
    case 1: r = 1; break;
    case 2: r = 2; break;
    default: r = 0; break;
    }
    return r;
}

int f0879ce60(int v) __asm__("FUN_0879ce60");
int f0879ce60(int v)
{
    int r;
    switch (v) {
    case 1: r = 7; break;
    case 2: r = 8; break;
    case 3: r = 9; break;
    case 5: r = 6; break;
    case 10: r = 11; break;
    default: r = 4; break;
    }
    return r;
}


void f0879ed4c(int *p) __asm__("FUN_0879ed4c");
void f0879ed4c(int *p)
{
    int v = *p;
    if (v > 0)
        v--;
    else
        v = 0;
    *p = v;
}

extern char s6670[] __asm__("s_09600670");
extern char s6688[] __asm__("s_09600688");
extern char s6690[] __asm__("s_09600690");
extern char s66a0[] __asm__("s_096006a0");
extern char s66c0[] __asm__("s_096006c0");
extern char s66d0[] __asm__("s_096006d0");

const char *f0879ea54(char *self) __asm__("FUN_0879ea54");
const char *f0879ea54(char *self)
{
    const char *r = s6670;
    switch (*(unsigned *)(self + 24)) {
    case 0: r = s6688; break;
    case 1: r = s6690; break;
    case 2: r = s66a0; break;
    case 3: r = s66c0; break;
    case 4: r = s66d0; break;
    }
    return r;
}

extern char s66e0[] __asm__("s_096006e0");
extern char s66e8[] __asm__("s_096006e8");
extern char s66f4[] __asm__("s_096006f4");

const char *f0879eaac(int a) __asm__("FUN_0879eaac");
const char *f0879eaac(int a)
{
    const char *r;
    switch (a) {
    case 0: r = s66e0; break;
    case 1: r = s66e8; break;
    default: r = s66f4; break;
    }
    return r;
}

void h08795aec(char *self, int *p) __asm__("FUN_08795aec");
void f08795cd8(char *self, int *p) __asm__("FUN_08795cd8");
void f08795cd8(char *self, int *p)
{
    if (*(int *)(self + 0xcc) != 0 && (unsigned)p[7] == 0xc0000000u)
        h08795aec(self, p);
}

void h08796fd8(char *self, int a) __asm__("FUN_08796fd8");
void f0879705c(char *self, int a) __asm__("FUN_0879705c");
void f0879705c(char *self, int a)
{
    int *s = (int *)(self + 64);
    s[14] = a;
    if (a == 0) {
        s[13] = 0;
        h08796fd8(self, 1);
    }
}

