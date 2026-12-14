/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAudioRouterBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setChannels(unsigned char mask);
    virtual void v5();
    virtual void setLowering(int on);
    virtual void setMute(int on);
};

struct CAudioManagementPresCtrl {
    CAudioRouterBase *router() { return (CAudioRouterBase *)((char *)this + 0x284); }
};

struct CPAMEngineering {
    int m_vptr;
    CAudioManagementPresCtrl *m_mgr;
    unsigned short m_channels;
    unsigned char m_entBits;
    void init(CAudioManagementPresCtrl *mgr) __asm__("FUN_087eee60");
};

void CPAMEngineering::init(CAudioManagementPresCtrl *mgr)
{
    m_vptr = 0x09635b00;
    m_mgr = mgr;
    m_channels = 0;
    m_entBits = 0;
    mgr->router()->setMute(0);
    m_mgr->router()->setChannels(m_entBits);
    m_mgr->router()->setLowering(0);
}
