/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CBrowserHandleAC1EPv=0x0839b170 _ZN12CBrowserBoxAnwEj=0x0807e738 _ZN12CBrowserBoxAC1EPv=0x0839b15c _ZN15CBrowserHandleBC1EPv=0x0839b1c8 _ZN12CBrowserBoxBnwEj=0x0807e738 _ZN12CBrowserBoxBC1EPv=0x0839b1b4 _ZN15CBrowserHandleCC1EPv=0x0839b2b0 _ZN12CBrowserBoxCnwEj=0x0807e738 _ZN12CBrowserBoxCC1EPv=0x0839b29c _ZN15CBrowserHandleDC1EPv=0x0839b308 _ZN12CBrowserBoxDnwEj=0x0807e738 _ZN12CBrowserBoxDC1EPv=0x0839b2f4 */

struct CBrowserBoxA {
    CBrowserBoxA(void *p);
    void *operator new(unsigned size) throw();
    int m_a;
    int m_b;
};

struct CBrowserHandleA {
    CBrowserHandleA(void *p);
    CBrowserBoxA *m_box;
};

CBrowserHandleA::CBrowserHandleA(void *p)
{
    m_box = 0;
    if (p)
        m_box = new CBrowserBoxA(p);
}

struct CBrowserBoxB {
    CBrowserBoxB(void *p);
    void *operator new(unsigned size) throw();
    int m_a;
    int m_b;
};

struct CBrowserHandleB {
    CBrowserHandleB(void *p);
    CBrowserBoxB *m_box;
};

CBrowserHandleB::CBrowserHandleB(void *p)
{
    m_box = 0;
    if (p)
        m_box = new CBrowserBoxB(p);
}

struct CBrowserBoxC {
    CBrowserBoxC(void *p);
    void *operator new(unsigned size) throw();
    int m_a;
    int m_b;
};

struct CBrowserHandleC {
    CBrowserHandleC(void *p);
    CBrowserBoxC *m_box;
};

CBrowserHandleC::CBrowserHandleC(void *p)
{
    m_box = 0;
    if (p)
        m_box = new CBrowserBoxC(p);
}

struct CBrowserBoxD {
    CBrowserBoxD(void *p);
    void *operator new(unsigned size) throw();
    int m_a;
    int m_b;
};

struct CBrowserHandleD {
    CBrowserHandleD(void *p);
    CBrowserBoxD *m_box;
};

CBrowserHandleD::CBrowserHandleD(void *p)
{
    m_box = 0;
    if (p)
        m_box = new CBrowserBoxD(p);
}
