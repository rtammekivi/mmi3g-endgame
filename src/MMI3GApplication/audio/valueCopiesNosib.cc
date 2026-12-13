/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9W091be46c=0x09a31388 _ZN9S091be46cC1ERKS_=0x091be46c */

struct W091be46c {
    W091be46c() {}
    virtual ~W091be46c();
    W091be46c &operator=(const W091be46c &o) __asm__("FUN_080641d0");
};

struct S091be46c {
    S091be46c(const S091be46c &o);
    short m_0;
    short m_2;
    int m_4;
    W091be46c m_8;
};

S091be46c::S091be46c(const S091be46c &o)
{
    m_0 = o.m_0;
    m_2 = o.m_2;
    m_4 = o.m_4;
    m_8 = o.m_8;
}
