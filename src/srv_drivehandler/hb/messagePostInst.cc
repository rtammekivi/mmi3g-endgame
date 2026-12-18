/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

struct CMessagePostData {
    void *m_0;
    int m_4;
    int m_8;
    int m_12;
};

struct CMessagePost {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void post();
    int m_4;
    char m_8[12];
    CMessagePostData m_data;
};


struct C08068ddc {
    CMessagePost *create() __asm__("FUN_08068bd8");
    void f(int b, int c, int d, const int e) __asm__("FUN_08068ddc");
};

void C08068ddc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}

struct C08073ddc {
    CMessagePost *create() __asm__("FUN_080739e0");
    void f(int b, int c, int d, const int e) __asm__("FUN_08073ddc");
};

void C08073ddc::f(int b, int c, int d, const int e)
{
    CMessagePost *m = create();
    m->m_data.m_0 = this;
    CMessagePostData &s = m->m_data;
    s.m_8 = b;
    s.m_4 = c;
    s.m_12 = d;
    m->m_4 = e;
    m->post();
}
