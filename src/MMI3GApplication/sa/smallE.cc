/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Seq {
    char m_0[16];
    int m_16;
};
void trace09139a04(Seq *, unsigned, int, int) __asm__("FUN_08094130");
char *mk09139a04(Seq *, int) __asm__("FUN_09139858");
void snd09139a04(Seq *, char *) __asm__("FUN_08093164");
struct D09139a04 {
    char m_0[8];
    char m_8;
    void set8(const char &v) { m_8 = v; }
};
int f09139a04(Seq *self, int a, char b) __asm__("FUN_09139a04");
int f09139a04(Seq *self, int a, char b)
{
    trace09139a04(self, 0x80000004, ++self->m_16, a);
    char *m = mk09139a04(self, 5);
    ((D09139a04 *)(m + 56))->set8(b);
    *(int *)(m + 52) = self->m_16;
    snd09139a04(self, m);
    return self->m_16;
}

struct T0913dae4 {
    bool eq(const T0913dae4 &v) __asm__("FUN_0913d400");
    int assign(const T0913dae4 &v) __asm__("FUN_0913d74c");
    char m_raw[16];
};
struct S0913dae4 {
    void set(const T0913dae4 &v) __asm__("FUN_0913dae4");
    void notify(unsigned id) __asm__("FUN_0913d78c");
    int &word(int base, int off) { return *(int *)((char *)this + base + off); }
    T0913dae4 &obj(int off) { return *(T0913dae4 *)((char *)this + off); }
};
void S0913dae4::set(const T0913dae4 &v)
{
    if (word(124, 56) != 2 || !obj(128).eq(v)) {
        obj(128).assign(v);
        notify(0xc0000005);
    }
}

struct T09140194 {
    bool eq(const T09140194 &v) __asm__("FUN_0806d7e8");
    int assign(const T09140194 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};
struct S09140194 {
    void set(const T09140194 &v) __asm__("FUN_09140194");
    void notify(unsigned id) __asm__("FUN_0914002c");
    int &word(int base, int off) { return *(int *)((char *)this + base + off); }
    T09140194 &obj(int off) { return *(T09140194 *)((char *)this + off); }
};
void S09140194::set(const T09140194 &v)
{
    if (word(124, 36) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000003);
    }
}

struct S09154a36 {
    unsigned char m_0, m_1, m_2;
    bool operator==(const S09154a36 &o) const __asm__("FUN_09154a36");
};
bool S09154a36::operator==(const S09154a36 &o) const
{
    bool r = true;
    if (this != &o) {
        r = m_0 == o.m_0;
        if (r) {
            r = m_1 == o.m_1;
            if (r)
                r = m_2 == o.m_2;
        }
    }
    return r;
}

extern const char name0913d300[] __asm__("s_099d32f4");
extern char vt0913d300[] __asm__("d_099d3264");
extern char g0913d300[] __asm__("d_09a31390");
void base0913d300(char *, const char *, int) __asm__("FUN_0806f134");
void m0913d300(char *) __asm__("FUN_0913d198");
void f0913d300(char *self) __asm__("FUN_0913d300");
void f0913d300(char *self)
{
    base0913d300(self, name0913d300, 30);
    char *g = g0913d300;
    *(char **)self = vt0913d300;
    char **p = (char **)(self + 112);
    *p = g;
    p++;
    *p = g;
    m0913d300(self + 128);
    char *q = self + 124;
    *(int *)(q + 36) = 0;
    *(int *)(q + 40) = 0;
    *(int *)(q + 44) = 0;
    *(int *)(q + 48) = 0;
    *(int *)(q + 52) = 0;
    *(int *)(q + 56) = 0;
}
