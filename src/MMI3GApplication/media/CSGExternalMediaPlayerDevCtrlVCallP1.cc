/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSGExternalMediaPlayerDevCtrlTarget {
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
};

struct CSGExternalMediaPlayerDevCtrlHolder {
    char m_0[12];
    CSGExternalMediaPlayerDevCtrlTarget *m_target;
};

class CSGExternalMediaPlayerDevCtrl {
public:
    void call4_08f90258() __asm__("FUN_08f90258");
    void call5_08f90284() __asm__("FUN_08f90284");
    void call6_08f902b0() __asm__("FUN_08f902b0");
    void call7_08f902dc() __asm__("FUN_08f902dc");
    void call8_08f90308() __asm__("FUN_08f90308");
    void call9_08f90334() __asm__("FUN_08f90334");
    void call10_08f90360() __asm__("FUN_08f90360");
    void call11_08f9038c() __asm__("FUN_08f9038c");
    void call12_08f903b8() __asm__("FUN_08f903b8");
    void call13_08f903e4() __asm__("FUN_08f903e4");
    void call14_08f90410() __asm__("FUN_08f90410");
    void call15_08f9043c() __asm__("FUN_08f9043c");
    void call16_08f90468() __asm__("FUN_08f90468");

private:
    CSGExternalMediaPlayerDevCtrlHolder &holder() { return *(CSGExternalMediaPlayerDevCtrlHolder *)((char *)this + 124); }
};

void CSGExternalMediaPlayerDevCtrl::call4_08f90258()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf4();
}

void CSGExternalMediaPlayerDevCtrl::call5_08f90284()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf5();
}

void CSGExternalMediaPlayerDevCtrl::call6_08f902b0()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf6();
}

void CSGExternalMediaPlayerDevCtrl::call7_08f902dc()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf7();
}

void CSGExternalMediaPlayerDevCtrl::call8_08f90308()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf8();
}

void CSGExternalMediaPlayerDevCtrl::call9_08f90334()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf9();
}

void CSGExternalMediaPlayerDevCtrl::call10_08f90360()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf10();
}

void CSGExternalMediaPlayerDevCtrl::call11_08f9038c()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf11();
}

void CSGExternalMediaPlayerDevCtrl::call12_08f903b8()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf12();
}

void CSGExternalMediaPlayerDevCtrl::call13_08f903e4()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf13();
}

void CSGExternalMediaPlayerDevCtrl::call14_08f90410()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf14();
}

void CSGExternalMediaPlayerDevCtrl::call15_08f9043c()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf15();
}

void CSGExternalMediaPlayerDevCtrl::call16_08f90468()
{
    CSGExternalMediaPlayerDevCtrlHolder &h = holder();
    if (h.m_target)
        h.m_target->vf16();
}
