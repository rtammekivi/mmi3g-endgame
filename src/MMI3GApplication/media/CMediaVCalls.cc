/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};

class CPMMEMediaRecorderPresCtrl {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    void forward_08775878() __asm__("FUN_08775878");
    void call3_08775744() __asm__("FUN_08775744");
    void call21_0877571c() __asm__("FUN_0877571c");
    void callee_0877510c() __asm__("FUN_0877510c");

private:
    char m_4[16];
    CPMMEMediaRecorderPresCtrlSub m_sub;
};

class CPMMEPlayerPresCtrl {
public:
    void forward_0877ee18() __asm__("FUN_0877ee18");
    void callee_091832a8() __asm__("FUN_091832a8");
};

void CPMMEMediaRecorderPresCtrl::forward_08775878()
{
    callee_0877510c();
}

void CPMMEMediaRecorderPresCtrl::call3_08775744()
{
    vf3();
}

void CPMMEMediaRecorderPresCtrl::call21_0877571c()
{
    CPMMEMediaRecorderPresCtrlSub *p = &m_sub;
    p->vf21();
}

void CPMMEPlayerPresCtrl::forward_0877ee18()
{
    callee_091832a8();
}

class CPMMEPlayerDVDCtrl {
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
    virtual void vf9(int a, int b);
    void call9_087b9818(int a) __asm__("FUN_087b9818");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CPMMEPlayerDVDCtrl::call9_087b9818(int a)
{
    vf9(a, word(0x320));
}
