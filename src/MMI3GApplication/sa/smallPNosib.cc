/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9B0907125cC2Ev=0x08112374 _ZN9T08073e7cC1Ev=0x08073e7c _ZN9S0907125cC1ERKS_=0x0907125c _ZN9S0914442cC1Ev=0x0914442c */

struct B0907125c {
    B0907125c();
    B0907125c &operator=(const B0907125c &) __asm__("FUN_081668fc");
    char m_[180];
};
struct T08073e7c {
    T08073e7c();
    T08073e7c &operator=(const T08073e7c &) __asm__("FUN_080d6bd4");
    char m_[16];
};
struct S0907125c : B0907125c {
    S0907125c(const S0907125c &o);
    int m_180;
    T08073e7c m_184;
    int m_200;
};

S0907125c::S0907125c(const S0907125c &o)
{
    B0907125c::operator=(o);
    m_180 = o.m_180;
    m_184 = o.m_184;
    m_200 = o.m_200;
}

struct X0913c71c {
    int m_0;
    int m_4;
    int *m_8;
    int m_12;
};
int w1_0913c71c(void *s, int *n) __asm__("FUN_0806232e");
void w2_0913c71c(int s, void *p) __asm__("FUN_0913c5de");
int f0913c71c(X0913c71c *self, int s) __asm__("FUN_0913c71c");
int f0913c71c(X0913c71c *self, int s)
{
    int n = self->m_0;
    w2_0913c71c(w1_0913c71c((void *)s, &n), &self->m_12);
    for (int i = 0; i < self->m_0; i++)
        w2_0913c71c(s, self->m_8 + i);
    return s;
}

extern int a0919bb5c __asm__("d_099d886c");
extern int b0919bb5c[] __asm__("d_099d8834");
void g0919bb5c(void *self, int v) __asm__("FUN_0919ba0c");
void f0919bb5c(void *self) __asm__("FUN_0919bb5c");
void f0919bb5c(void *self)
{
    g0919bb5c(self, a0919bb5c);
    for (unsigned i = 0; i < 14; i++)
        g0919bb5c(self, b0919bb5c[i]);
}

struct S0914442c {
    S0914442c();
    int m_0;
    float m_4;
    float m_8;
    int m_12;
};

S0914442c::S0914442c() : m_0(0), m_4(0.0f), m_8(0.0f), m_12(0)
{
}

void del0907de84(int p) __asm__("FUN_0805e7a0");
int f0907de84(int **self, int p) __asm__("FUN_0907de84");
int f0907de84(int **self, int p)
{
    if (!*self) {
        del0907de84(p);
        return 0;
    }
    int o = **self;
    if (o)
        if (p != o)
            del0907de84(o);
    **self = p;
    return p;
}

struct E0806d7e8 {
    bool operator==(const E0806d7e8 &) const __asm__("FUN_0806d7e8");
    int m_0;
};
struct S0907a730 {
    int m_0;
    E0806d7e8 m_4;
    E0806d7e8 m_8;
    int m_12;
    unsigned char m_16;
    bool operator==(const S0907a730 &o) const __asm__("FUN_0907a730");
};

bool S0907a730::operator==(const S0907a730 &o) const
{
    if ((m_0 & 0xffff) == (o.m_0 & 0xffff) && m_4 == o.m_4 && m_8 == o.m_8 && m_12 == o.m_12 && m_16 == o.m_16)
        return true;
    else
        return false;
}
