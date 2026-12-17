/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */

struct B08439cb4 {
    int m_0;
    B08439cb4 &operator=(const B08439cb4 &o) __asm__("FUN_08439c94");
};
struct E08439cb4 {
    B08439cb4 m_0;
    int m_4;
    E08439cb4 &operator=(const E08439cb4 &o) __asm__("FUN_08439cb4");
};

E08439cb4 &E08439cb4::operator=(const E08439cb4 &o)
{
    if (this != &o) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

struct B0843aba4 {
    int m_0, m_4;
    B0843aba4 &operator=(const B0843aba4 &o) __asm__("FUN_0843ab88");
};
struct E0843aba4 {
    B0843aba4 m_0;
    int m_8;
    E0843aba4 &operator=(const E0843aba4 &o) __asm__("FUN_0843aba4");
};

E0843aba4 &E0843aba4::operator=(const E0843aba4 &o)
{
    if (this != &o) {
        m_0 = o.m_0;
        m_8 = o.m_8;
    }
    return *this;
}

struct K08439662 {
    unsigned hi, lo;
};
struct C08439662 {
    int compare(const K08439662 &a, const K08439662 &b) const __asm__("FUN_08439662");
};

int C08439662::compare(const K08439662 &a, const K08439662 &b) const
{
    if (a.hi > b.hi || (a.hi == b.hi && a.lo > b.lo))
        return -1;
    if (b.hi > a.hi || (b.hi == a.hi && b.lo > a.lo))
        return 1;
    return 0;
}

struct W0860ea70 {
    int eq(const W0860ea70 &w) const __asm__("FUN_08609cf4");
    char m_[12];
};
struct L0860ea70 {
    int m_count;
    int m_capacity;
    W0860ea70 *m_data;
    int lastIndexOf(const W0860ea70 &w) const __asm__("FUN_0860ea70");
};

int L0860ea70::lastIndexOf(const W0860ea70 &w) const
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

struct E08609670 {
    int m;
};
struct S08609670 {
    S08609670 &put(const int &v) __asm__("FUN_0806232e");
    S08609670 &put(const E08609670 &e) __asm__("FUN_08609516");
};
struct L08609670 {
    int m_count;
    int m_capacity;
    E08609670 *m_data;
    E08609670 m_dflt;
    S08609670 &write(S08609670 &s) const __asm__("FUN_08609670");
};

S08609670 &L08609670::write(S08609670 &s) const
{
    s.put((int)m_count).put(m_dflt);
    for (int i = 0; i < m_count; i++)
        s.put(m_data[i]);
    return s;
}

struct K0843982a {
    unsigned short hi, lo;
};
struct C0843982a {
    int compare(const K0843982a &a, const K0843982a &b) const __asm__("FUN_0843982a");
};

int C0843982a::compare(const K0843982a &a, const K0843982a &b) const
{
    if (a.hi > b.hi || (a.hi == b.hi && a.lo > b.lo))
        return -1;
    if (b.hi > a.hi || (b.hi == a.hi && b.lo > a.lo))
        return 1;
    return 0;
}

struct K08439be4;
struct F08439be4 {
    int compare(const char *e, const K08439be4 &k) __asm__("FUN_08438ea0");
};
struct L08439be4 {
    int m_count;
    char m_4[16];
    int m_20;
    F08439be4 m_24;
    int lowerBound(const K08439be4 &k) __asm__("FUN_08438f44");
    const char *at(int i) __asm__("FUN_084386a4");
    void insertAt(int i, int n, const K08439be4 &k) __asm__("FUN_08439a7c");
    int insert(const K08439be4 &k) __asm__("FUN_08439be4");
};

int L08439be4::insert(const K08439be4 &k)
{
    int r = 0;
    int i = lowerBound(k);
    if (m_20 || i >= m_count || m_24.compare(at(i), k)) {
        insertAt(i, 1, k);
        r = 1;
    }
    return r;
}

struct K0843a194;
struct F0843a194 {
    int compare(const char *e, const K0843a194 &k) __asm__("FUN_08439888");
};
struct L0843a194 {
    int m_count;
    char m_4[16];
    int m_20;
    F0843a194 m_24;
    int lowerBound(const K0843a194 &k) __asm__("FUN_08439910");
    const char *at(int i) __asm__("FUN_084386dc");
    void insertAt(int i, int n, const K0843a194 &k) __asm__("FUN_0843a02c");
    int insert(const K0843a194 &k) __asm__("FUN_0843a194");
};

int L0843a194::insert(const K0843a194 &k)
{
    int r = 0;
    int i = lowerBound(k);
    if (m_20 || i >= m_count || m_24.compare(at(i), k)) {
        insertAt(i, 1, k);
        r = 1;
    }
    return r;
}

struct K0843baf4;
struct F0843baf4 {
    int compare(const char *e, const K0843baf4 &k) __asm__("FUN_084396a0");
};
struct L0843baf4 {
    int m_count;
    char m_4[20];
    int m_24;
    F0843baf4 m_28;
    int lowerBound(const K0843baf4 &k) __asm__("FUN_0843972c");
    const char *at(int i) __asm__("FUN_0843852c");
    void insertAt(int i, int n, const K0843baf4 &k) __asm__("FUN_0843b988");
    int insert(const K0843baf4 &k) __asm__("FUN_0843baf4");
};

int L0843baf4::insert(const K0843baf4 &k)
{
    int r = 0;
    int i = lowerBound(k);
    if (m_24 || i >= m_count || m_28.compare(at(i), k)) {
        insertAt(i, 1, k);
        r = 1;
    }
    return r;
}

struct E086097e8 {
    int m;
};
struct S086097e8 {
    S086097e8 &get(int &v) __asm__("FUN_08062310");
    S086097e8 &get(E086097e8 &e) __asm__("FUN_086094f8");
};
struct L086097e8 {
    int m_count;
    int m_capacity;
    E086097e8 *m_data;
    E086097e8 m_dflt;
    void resize(int n) __asm__("FUN_08609778");
    S086097e8 &read(S086097e8 &s) __asm__("FUN_086097e8");
};

S086097e8 &L086097e8::read(S086097e8 &s)
{
    int n = 0;
    s.get(n).get(m_dflt);
    resize(n);
    for (int i = 0; i < n; i++)
        s.get(m_data[i]);
    m_count = n;
    return s;
}
