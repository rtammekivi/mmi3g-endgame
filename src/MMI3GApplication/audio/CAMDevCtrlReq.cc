/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN6AMReqDC1ERKh=0x08f6c8f4 */

struct AMReqC {
    int m_t;
    char m_b;
    int m_c;
};

struct AMReqD {
    AMReqD(const unsigned char &b) __asm__("FUN_08f6c8f4");
    char m_0[12];
};

struct AMMgr2 {
    char m_0[64];
    struct {
        char m_0[44];
        int m_44;
    } m_s64;
    void callC(const void *r, const void *a, const void *b) __asm__("FUN_083508b0");
    void callG(const void *a, const void *b) __asm__("FUN_0834fac8");
    void callI(const void *a, const void *b) __asm__("FUN_08351310");
};

struct AMSub2 {
    char m_0[28];
    char *m_mgr;
};

class CAMDevCtrl {
public:
    void g0() __asm__("FUN_08363be8");
    void g1(const unsigned char &a) __asm__("FUN_08363dd0");
    void g2(const int &a) __asm__("FUN_08363e40");

private:
    AMSub2 &sub() { return *(AMSub2 *)((char *)this + 124); }
    AMMgr2 *mgr() { return (AMMgr2 *)(sub().m_mgr + 0x89c); }
    char m_0[124];
};

void CAMDevCtrl::g0()
{
    AMReqC r;
    r.m_c = *(int *)(sub().m_mgr + 0x14c);
    r.m_t = 0;
    r.m_b = 0;
    mgr()->callC(&r, &r.m_b, &r.m_c);
}

void CAMDevCtrl::g1(const unsigned char &a)
{
    AMMgr2 *m = mgr();
    int z = 0;
    AMReqD s(a);
    m->callG(&z, &s);
}

void CAMDevCtrl::g2(const int &a)
{
    mgr()->m_s64.m_44 = 1;
    int v = *(int *)(sub().m_mgr + 0x14c);
    mgr()->callI(&a, &v);
}
