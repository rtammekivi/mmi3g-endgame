/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPMMEPlayerPresCtrlPre {
    char m_0[60];
};

struct CPMMEPlayerPresCtrlNear {
    char m_0[52];
    int m_52;
    char m_56[4];
};

struct CPMMEPlayerPresCtrlFar {
    int m_0;
    int m_4;
};

class CPMMEPlayerPresCtrl : public CPMMEPlayerPresCtrlPre, public CPMMEPlayerPresCtrlNear, public CPMMEPlayerPresCtrlFar {
public:
    virtual void vf0();
    void setc0000002(int v) __asm__("FUN_09188844");
    void notify9188730(unsigned id) __asm__("FUN_09188730");
};

void CPMMEPlayerPresCtrl::setc0000002(int v)
{
    CPMMEPlayerPresCtrlFar *f = this;
    if (f->m_4 != 2 || ((CPMMEPlayerPresCtrlNear *)((char *)f - 60))->m_52 != v) {
        m_52 = v;
        notify9188730(0xc0000002);
    }
}
