/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPMMEPlayerPresCtrlPre {
    char m_0[60];
};

struct CPMMEPlayerPresCtrlSub {
    char m_0[44];
    int m_44;
    int m_48;
    int m_52;
    int m_56;
};

class CPMMEPlayerPresCtrl : public CPMMEPlayerPresCtrlPre, public CPMMEPlayerPresCtrlSub {
public:
    virtual void vf0();
    void setc0000019(int v) __asm__("FUN_09184478");
    void setc0000018(int v) __asm__("FUN_091844b4");
    void setc0000017(int v) __asm__("FUN_091844f0");
    void setc000000e(int v) __asm__("FUN_0918460c");
    void setc000000d(int v) __asm__("FUN_091846a8");
    void setc0000013(int v) __asm__("FUN_09184744");
    void setc000000b(int v) __asm__("FUN_09184780");
    void setc0000005(int v) __asm__("FUN_091847bc");
    void setc0000012(int v) __asm__("FUN_091847f8");
    void setc000000a(int v) __asm__("FUN_09184b54");
    void setc0000016(const int &v) __asm__("FUN_0918452c");
    void setc0000015(const int &v) __asm__("FUN_0918456c");
    void setc0000000(const int &v) __asm__("FUN_09184ad4");
    void setc0000004(const int &v) __asm__("FUN_09184b14");
    void setc0000007(const int &v) __asm__("FUN_09184b90");
    void notify9183c24(unsigned id) __asm__("FUN_09183c24");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CPMMEPlayerPresCtrl::setc0000019(int v)
{
    if (word(604) != 2 || word(500) != v) {
        word(500) = v;
        notify9183c24(0xc0000019);
    }
}

void CPMMEPlayerPresCtrl::setc0000018(int v)
{
    if (word(600) != 2 || word(496) != v) {
        word(496) = v;
        notify9183c24(0xc0000018);
    }
}

void CPMMEPlayerPresCtrl::setc0000017(int v)
{
    if (word(596) != 2 || word(492) != v) {
        word(492) = v;
        notify9183c24(0xc0000017);
    }
}

void CPMMEPlayerPresCtrl::setc000000e(int v)
{
    if (word(580) != 2 || word(476) != v) {
        word(476) = v;
        notify9183c24(0xc000000e);
    }
}

void CPMMEPlayerPresCtrl::setc000000d(int v)
{
    if (word(572) != 2 || word(456) != v) {
        word(456) = v;
        notify9183c24(0xc000000d);
    }
}

void CPMMEPlayerPresCtrl::setc0000013(int v)
{
    if (word(564) != 2 || word(420) != v) {
        word(420) = v;
        notify9183c24(0xc0000013);
    }
}

void CPMMEPlayerPresCtrl::setc000000b(int v)
{
    if (word(560) != 2 || word(416) != v) {
        word(416) = v;
        notify9183c24(0xc000000b);
    }
}

void CPMMEPlayerPresCtrl::setc0000005(int v)
{
    if (word(556) != 2 || word(412) != v) {
        word(412) = v;
        notify9183c24(0xc0000005);
    }
}

void CPMMEPlayerPresCtrl::setc0000012(int v)
{
    if (word(552) != 2 || word(408) != v) {
        word(408) = v;
        notify9183c24(0xc0000012);
    }
}

void CPMMEPlayerPresCtrl::setc000000a(int v)
{
    if (word(508) != 2 || m_48 != v) {
        m_48 = v;
        notify9183c24(0xc000000a);
    }
}

void CPMMEPlayerPresCtrl::setc0000016(const int &v)
{
    if (word(592) != 2 || word(488) != v) {
        word(488) = v;
        notify9183c24(0xc0000016);
    }
}

void CPMMEPlayerPresCtrl::setc0000015(const int &v)
{
    if (word(588) != 2 || word(484) != v) {
        word(484) = v;
        notify9183c24(0xc0000015);
    }
}

void CPMMEPlayerPresCtrl::setc0000000(const int &v)
{
    if (word(516) != 2 || m_56 != v) {
        m_56 = v;
        notify9183c24(0xc0000000);
    }
}

void CPMMEPlayerPresCtrl::setc0000004(const int &v)
{
    if (word(512) != 2 || m_52 != v) {
        m_52 = v;
        notify9183c24(0xc0000004);
    }
}

void CPMMEPlayerPresCtrl::setc0000007(const int &v)
{
    if (word(504) != 2 || m_44 != v) {
        m_44 = v;
        notify9183c24(0xc0000007);
    }
}
