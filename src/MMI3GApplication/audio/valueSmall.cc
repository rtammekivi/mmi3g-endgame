/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9T09075e78C1Ei=0x080787e0 _ZN9S09075e78C1Ev=0x09075e78 _ZN9T0907ae58C1ERKS_=0x08078b38 _ZN9S0907ae58C1ERKS_=0x0907ae58 */

struct S091a5eea {
    bool operator==(const S091a5eea &o) const __asm__("FUN_091a5eea");
    unsigned char m_0;
    int m_4;
    int m_8;
};

bool S091a5eea::operator==(const S091a5eea &o) const
{
    if (this == &o)
        return true;
    bool r = m_0 == o.m_0;
    if (r) {
        r = m_4 == o.m_4;
        if (r)
            r = m_8 == o.m_8;
    }
    return r;
}

struct T09075e78 {
    T09075e78(int v);
    int m_0;
};

struct S09075e78 {
    S09075e78();
    short m_0;
    char m_2;
    short m_4;
    T09075e78 m_8;
    T09075e78 m_12;
};

S09075e78::S09075e78() : m_0(0), m_2(0), m_4(0), m_8(0), m_12(0)
{
}

struct T0907ae58 {
    T0907ae58(const T0907ae58 &o);
    int m_0;
};

struct S0907ae58 {
    S0907ae58(const S0907ae58 &o);
    char m_0;
    char m_1;
    char m_2;
    char m_3;
    char m_4;
    T0907ae58 m_8;
};

S0907ae58::S0907ae58(const S0907ae58 &o) : m_0(o.m_0), m_1(o.m_1), m_2(o.m_2), m_3(o.m_3), m_4(o.m_4), m_8(o.m_8)
{
}

struct D091b8eec {
    void setValue(const long long &v) { m_8 = v; }
    char m_0[8];
    long long m_8;
};
struct M091b8eec {
    char m_0[56];
    D091b8eec m_data;
};
struct C091b8eec {
    M091b8eec *create(int kind) __asm__("FUN_091b8e58");
    void send(M091b8eec *m) __asm__("FUN_08093164");
    void f(const long long &value) __asm__("FUN_091b8eec");
};

void C091b8eec::f(const long long &value)
{
    M091b8eec *m = create(1);
    m->m_data.setValue(value);
    send(m);
}

struct S08368fe4 {
    void fill() __asm__("FUN_08368fe4");
    short *m_0;
    unsigned m_4;
};

void S08368fe4::fill()
{
    if (m_0) {
        for (unsigned i = 0; i < m_4; i++)
            m_0[i] = 0x7fff;
    }
}

extern const int parent08351b5c[] __asm__("d_09491c14");

struct C08351b5c {
    bool isInState(int state) const __asm__("FUN_08351b5c");
    char m_0[108];
    int m_state;
};

bool C08351b5c::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 17; s = parent08351b5c[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

int compare09061d30(const void *a, const void *b, unsigned n) __asm__("FUN_0804b44c");
bool equal09061d30(const int *a, const int *b, int n) __asm__("FUN_09061d30");

bool equal09061d30(const int *a, const int *b, int n)
{
    bool r = a == b;
    if (!r) {
        bool valid = a && b;
        if (valid && n >= 0) {
            r = true;
            if (n > 0)
                r = compare09061d30(a, b, n * 4) == 0;
        }
    }
    return r;
}
