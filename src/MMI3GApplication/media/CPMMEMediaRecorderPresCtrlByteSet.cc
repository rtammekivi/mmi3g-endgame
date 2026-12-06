/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPMMEMediaRecorderPresCtrlPre {
    char m_0[120];
};

struct CPMMEMediaRecorderPresCtrlFlags {
    int m_0;
    int m_4;
};

class CPMMEMediaRecorderPresCtrl : public CPMMEMediaRecorderPresCtrlPre, public CPMMEMediaRecorderPresCtrlFlags {
public:
    virtual void vf0();
    void setc0000002(unsigned char v) __asm__("FUN_091932b4");
    void notify91931a0(unsigned id) __asm__("FUN_091931a0");
};

void CPMMEMediaRecorderPresCtrl::setc0000002(unsigned char v)
{
    CPMMEMediaRecorderPresCtrlFlags *s = this;
    if (s->m_4 != 2 || *((unsigned char *)s - 8) != v) {
        *((unsigned char *)s - 8) = v;
        notify91931a0(0xc0000002);
    }
}
