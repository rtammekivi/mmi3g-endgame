/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

void edtor08045f98(char *) __asm__("FUN_0805a7c4");
void del08045f98(char *) __asm__("FUN_08055104");
void f08045f98(char *self) __asm__("FUN_08045f98");
void f08045f98(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 24 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 24;
            edtor08045f98(e);
        }
        del08045f98(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08045f98(self + 12);
}

struct E08047f60 {
    int m;
};
struct S08047f60 {
    S08047f60 &get(int &v) __asm__("FUN_08047d00");
    S08047f60 &get(E08047f60 &e) __asm__("FUN_080500e4");
};
struct L08047f60 {
    int m_count;
    int m_capacity;
    E08047f60 *m_data;
    E08047f60 m_dflt;
    void resize(int n) __asm__("FUN_08047ea8");
    S08047f60 &read(S08047f60 &s) __asm__("FUN_08047f60");
};

S08047f60 &L08047f60::read(S08047f60 &s)
{
    int n = 0;
    s.get(n).get(m_dflt);
    resize(n);
    for (int i = 0; i < n; i++)
        s.get(m_data[i]);
    m_count = n;
    return s;
}

void *wrInt_08048004(void *s, const unsigned &v) __asm__("FUN_08047d1e");
void *wrElem_08048004(void *s, const void *e) __asm__("FUN_0804fe5c");
struct E08048004 { char m_0[4]; };
struct L08048004 {
    int m_count;
    int m_cap;
    E08048004 *m_data;
    E08048004 m_default;
    void *write(void *s) const __asm__("FUN_08048004");
};
void *L08048004::write(void *s) const
{
    wrElem_08048004(wrInt_08048004(s, (unsigned)m_count), &m_default);
    for (int i = 0; i < m_count; i++)
        wrElem_08048004(s, &m_data[i]);
    return s;
}

struct W0804af10 {
    int eq(const W0804af10 &w) const __asm__("FUN_0804ae74");
    char m_[12];
};
struct L0804af10 {
    int m_count;
    int m_capacity;
    W0804af10 *m_data;
    int lastIndexOf(const W0804af10 &w) const __asm__("FUN_0804af10");
};

int L0804af10::lastIndexOf(const W0804af10 &w) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            if (--i == -1)
                break;
        } while (!w.eq(m_data[i]));
    }
    return i;
}

void edtor08058ea8(char *) __asm__("FUN_08058e10");
void del08058ea8(char *) __asm__("FUN_08055104");
void f08058ea8(char *self) __asm__("FUN_08058ea8");
void f08058ea8(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 12 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 12;
            edtor08058ea8(e);
        }
        del08058ea8(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08058ea8(self + 12);
}

void edtor080715d0(char *) __asm__("FUN_080714d4");
void del080715d0(char *) __asm__("FUN_08055104");
void f080715d0(char *self) __asm__("FUN_080715d0");
void f080715d0(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 20 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 20;
            edtor080715d0(e);
        }
        del080715d0(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor080715d0(self + 12);
}

void edtor0806a790(char *) __asm__("FUN_0806a72c");
void del0806a790(char *) __asm__("FUN_08055104");
void f0806a790(char *self) __asm__("FUN_0806a790");
void f0806a790(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 16 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 16;
            edtor0806a790(e);
        }
        del0806a790(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor0806a790(self + 12);
}
