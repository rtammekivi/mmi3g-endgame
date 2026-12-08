/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Pair28F {
    short a;
    short b;
};

struct Ls28F {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const char &, const Pair28F &, int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(const char &, const Pair28F &, int);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
};

struct O28F {
    char m_pad[24];
    Ls28F *m_ls;
    void f(const char &kind, const Pair28F &p, int c) __asm__("FUN_0842c81c");
};

void O28F::f(const char &kind, const Pair28F &p, int c)
{
    if (kind == 0 && p.a == 0 && p.b == 0 && m_ls)
        m_ls->v11();
    if (m_ls)
        m_ls->v9(kind, p, c);
    if (kind == -1 && p.a == 0 && p.b == 0 && m_ls)
        m_ls->v13();
}

struct Ls28G {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const char &, const Pair28F &, int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

struct O28G {
    char m_pad[24];
    Ls28G *m_ls;
    void f(const char &kind, const Pair28F &p, int c) __asm__("FUN_089b9768");
};

void O28G::f(const char &kind, const Pair28F &p, int c)
{
    if (kind == 0 && p.a == 0 && p.b == 0 && m_ls)
        m_ls->v6();
    if (m_ls) {
        m_ls->v4(kind, p, c);
        if (kind == -1 && p.a == 0 && p.b == 0 && m_ls)
            m_ls->v8();
    }
}
