/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct AMReq1 {
    int m_t;
    AMReq1(int t) : m_t(t) {}
};

struct AMMgr {
    char m_0[100];
    int m_vol;
    int m_flag;
    void callA(const AMReq1 &r) __asm__("FUN_083514cc");
    void callB(const void *r, const void *a) __asm__("FUN_08350ad0");
    void callC(const void *r, const void *a, const void *b, const void *c) __asm__("FUN_083508b0");
    void callD(const void *r, const void *a, const void *b) __asm__("FUN_0835035c");
    void callE(const void *r, const void *a) __asm__("FUN_08350004");
    void callF(const void *r, const void *a) __asm__("FUN_0834fca0");
    void callG(const void *r, const void *a) __asm__("FUN_0834fac8");
    void callH(const void *r, const void *a) __asm__("FUN_0834f934");
};

struct AMSub {
    char m_0[28];
    char *m_mgr;
};

struct AMReq2 {
    int m_t;
    int m_u;
    AMReq2(int t, int u) : m_t(t), m_u(u) {}
};

struct AMReq3 {
    int m_t;
    char m_b;
    int m_c;
    AMReq3(int t, char b) : m_t(t), m_b(b) {}
};

struct AMReq4 {
    int m_t;
    char m_b;
    AMReq4() {}
    AMReq4(int t, char b) : m_t(t), m_b(b) {}
};

class CAMDevCtrl {
public:
    void f2(const int &v) __asm__("FUN_08363b4c");
    void f6(const int &a, const int &b) __asm__("FUN_08363c68");
    void f7(const int &a) __asm__("FUN_08363c98");
    void f8(const int &a) __asm__("FUN_08363ccc");
    void f9() __asm__("FUN_08363cf8");
    void f12(const int &a) __asm__("FUN_08363da4");
    void f13(const int &a) __asm__("FUN_08363e10");
    void f10(const int &a) __asm__("FUN_08363d48");

private:
    AMSub &sub() { return *(AMSub *)((char *)this + 124); }
    AMMgr *mgr() { return (AMMgr *)(sub().m_mgr + 0x89c); }
    char m_0[124];
};

void CAMDevCtrl::f2(const int &v)
{
    char *base = sub().m_mgr;
    AMReq1 r(1);
    ((AMMgr *)(base + 0x89c))->callB(&r, &v);
}

void CAMDevCtrl::f6(const int &a, const int &b)
{
    char *base = sub().m_mgr;
    AMReq1 r(1);
    ((AMMgr *)(base + 0x89c))->callD(&r, &a, &b);
}

void CAMDevCtrl::f7(const int &a)
{
    char *base = sub().m_mgr;
    AMReq2 r(0, 0);
    ((AMMgr *)(base + 0x89c))->callD(&r, &a, &r.m_u);
}

void CAMDevCtrl::f8(const int &a)
{
    char *base = sub().m_mgr;
    AMReq1 r(1);
    ((AMMgr *)(base + 0x89c))->callE(&r, &a);
}

void CAMDevCtrl::f9()
{
    char *base = sub().m_mgr;
    AMReq2 r(0, 0);
    ((AMMgr *)(base + 0x89c))->callE(&r, &r.m_u);
}

void CAMDevCtrl::f10(const int &a)
{
    char *base = sub().m_mgr;
    AMReq1 r(1);
    ((AMMgr *)(base + 0x89c))->callF(&r, &a);
}

void CAMDevCtrl::f12(const int &a)
{
    char *base = sub().m_mgr;
    AMReq1 r(1);
    ((AMMgr *)(base + 0x89c))->callG(&r, &a);
}

void CAMDevCtrl::f13(const int &a)
{
    AMReq1 r(*(int *)(sub().m_mgr + 0x14c));
    mgr()->callH(&a, &r);
}
