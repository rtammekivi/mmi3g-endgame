/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct L085a201c {
    int m_0;
};
struct M085a201c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L085a201c *m_4;
};
M085a201c *create085a201c(const int &kind) __asm__("FUN_085a1fe4");
struct C085a201c {
    void f(int kind) __asm__("FUN_085a201c");
    char m_0[16];
    L085a201c m_16;
};
void C085a201c::f(int kind)
{
    M085a201c *m = create085a201c(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}

struct L088ec678 {
    int m_0;
};
struct M088ec678 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    L088ec678 *m_4;
};
M088ec678 *create088ec678(const int &kind) __asm__("FUN_088ec640");
struct C088ec678 {
    void f(int kind) __asm__("FUN_088ec678");
    char m_0[16];
    L088ec678 m_16;
};
void C088ec678::f(int kind)
{
    M088ec678 *m = create088ec678(kind);
    if (m) {
        m->m_4 = &m_16;
        m->post();
    }
}
