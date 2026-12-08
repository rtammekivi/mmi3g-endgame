/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CPMMEMediaRecorderPresCtrlTarget {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};

class CPMMEMediaRecorderPresCtrlSub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};

class CPMMEMediaRecorderPresCtrl {
public:
    void call8_08775634() __asm__("FUN_08775634");
    void call9_0877565c() __asm__("FUN_0877565c");
    void call6_08775684() __asm__("FUN_08775684");
    void call5_08775a98() __asm__("FUN_08775a98");

private:
    char m_0[20];
    CPMMEMediaRecorderPresCtrlSub m_sub;
};

void CPMMEMediaRecorderPresCtrl::call8_08775634()
{
    CPMMEMediaRecorderPresCtrlSub *p = &m_sub;
    p->vf8();
}

void CPMMEMediaRecorderPresCtrl::call9_0877565c()
{
    CPMMEMediaRecorderPresCtrlSub *p = &m_sub;
    p->vf9();
}

void CPMMEMediaRecorderPresCtrl::call6_08775684()
{
    CPMMEMediaRecorderPresCtrlSub *p = &m_sub;
    p->vf6();
}

void CPMMEMediaRecorderPresCtrl::call5_08775a98()
{
    CPMMEMediaRecorderPresCtrlSub *p = &m_sub;
    p->vf5();
}
