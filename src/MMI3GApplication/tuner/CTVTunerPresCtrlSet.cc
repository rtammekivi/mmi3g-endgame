/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CTVTunerPresCtrl {
public:
    void setc0000003(const int &v) __asm__("FUN_091c0568");
    void setc0000004(const int &v) __asm__("FUN_091c0528");
    void setc0000005(const int &v) __asm__("FUN_091c04e8");
    void setc0000011(const int &v) __asm__("FUN_091c0484");
    void setc0000006(const int &v) __asm__("FUN_091c0444");
    void setc0000012(const int &v) __asm__("FUN_091c0404");
    void setc0000007(const int &v) __asm__("FUN_091c03c4");
    void setc0000008(const int &v) __asm__("FUN_091c0384");
    void setc000000d(const int &v) __asm__("FUN_091c023c");
    void setc0000014(const int &v) __asm__("FUN_091c0130");
    void setc0000018(int v) __asm__("FUN_091c0058");
    void notify91bf7d4(unsigned id) __asm__("FUN_091bf7d4");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CTVTunerPresCtrl::setc0000003(const int &v)
{
    if (word(500) != 2 || word(220) != v) {
        word(220) = v;
        notify91bf7d4(0xc0000003);
    }
}

void CTVTunerPresCtrl::setc0000004(const int &v)
{
    if (word(504) != 2 || word(224) != v) {
        word(224) = v;
        notify91bf7d4(0xc0000004);
    }
}

void CTVTunerPresCtrl::setc0000005(const int &v)
{
    if (word(508) != 2 || word(228) != v) {
        word(228) = v;
        notify91bf7d4(0xc0000005);
    }
}

void CTVTunerPresCtrl::setc0000011(const int &v)
{
    if (word(516) != 2 || word(236) != v) {
        word(236) = v;
        notify91bf7d4(0xc0000011);
    }
}

void CTVTunerPresCtrl::setc0000006(const int &v)
{
    if (word(520) != 2 || word(240) != v) {
        word(240) = v;
        notify91bf7d4(0xc0000006);
    }
}

void CTVTunerPresCtrl::setc0000012(const int &v)
{
    if (word(524) != 2 || word(244) != v) {
        word(244) = v;
        notify91bf7d4(0xc0000012);
    }
}

void CTVTunerPresCtrl::setc0000007(const int &v)
{
    if (word(528) != 2 || word(248) != v) {
        word(248) = v;
        notify91bf7d4(0xc0000007);
    }
}

void CTVTunerPresCtrl::setc0000008(const int &v)
{
    if (word(532) != 2 || word(252) != v) {
        word(252) = v;
        notify91bf7d4(0xc0000008);
    }
}

void CTVTunerPresCtrl::setc000000d(const int &v)
{
    if (word(552) != 2 || word(296) != v) {
        word(296) = v;
        notify91bf7d4(0xc000000d);
    }
}

void CTVTunerPresCtrl::setc0000014(const int &v)
{
    if (word(568) != 2 || word(424) != v) {
        word(424) = v;
        notify91bf7d4(0xc0000014);
    }
}

void CTVTunerPresCtrl::setc0000018(int v)
{
    if (word(584) != 2 || word(480) != v) {
        word(480) = v;
        notify91bf7d4(0xc0000018);
    }
}
