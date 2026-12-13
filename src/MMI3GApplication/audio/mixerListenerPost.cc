/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct L08350d44 {
    int m_0;
};
struct M08350d44 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L08350d44 *m_4;
};
M08350d44 *create08350d44(const int &kind) __asm__("FUN_08350d0c");
struct C08350d44 {
    void f(int kind) __asm__("FUN_08350d44");
    char m_0[16];
    L08350d44 m_16;
};
void C08350d44::f(int kind)
{
    M08350d44 *m = create08350d44(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}

struct L0835269c {
    int m_0;
};
struct M0835269c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L0835269c *m_4;
};
M0835269c *create0835269c(const int &kind) __asm__("FUN_08352664");
struct C0835269c {
    void f(int kind) __asm__("FUN_0835269c");
    char m_0[16];
    L0835269c m_16;
};
void C0835269c::f(int kind)
{
    M0835269c *m = create0835269c(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}
