/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct L0921c7a4 {
    int m_0;
};
struct M0921c7a4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L0921c7a4 *m_4;
};
M0921c7a4 *create0921c7a4(const int &kind) __asm__("FUN_0921c76c");
struct C0921c7a4 {
    void f(int kind) __asm__("FUN_0921c7a4");
    char m_0[16];
    L0921c7a4 m_16;
};
void C0921c7a4::f(int kind)
{
    M0921c7a4 *m = create0921c7a4(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}

struct L0921e364 {
    int m_0;
};
struct M0921e364 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L0921e364 *m_4;
};
M0921e364 *create0921e364(const int &kind) __asm__("FUN_0921e32c");
struct C0921e364 {
    void f(int kind) __asm__("FUN_0921e364");
    char m_0[16];
    L0921e364 m_16;
};
void C0921e364::f(int kind)
{
    M0921e364 *m = create0921e364(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}

struct L09223808 {
    int m_0;
};
struct M09223808 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L09223808 *m_4;
};
M09223808 *create09223808(const int &kind) __asm__("FUN_092237d0");
struct C09223808 {
    void f(int kind) __asm__("FUN_09223808");
    char m_0[16];
    L09223808 m_16;
};
void C09223808::f(int kind)
{
    M09223808 *m = create09223808(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}
