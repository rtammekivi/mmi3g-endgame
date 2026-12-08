/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAMFMTunerPresCtrl {
public:
    void setc0000001(int v) __asm__("FUN_0912b4f4");
    void setc0000003(const int &v) __asm__("FUN_0912b4b4");
    void setc0000005(const int &v) __asm__("FUN_0912b438");
    void setc000000a(const int &v) __asm__("FUN_0912b3f8");
    void setc000000c(const int &v) __asm__("FUN_0912ea0c");
    void setc000000e(const int &v) __asm__("FUN_0912e99c");
    void setc0000000(const int &v) __asm__("FUN_0912e95c");
    void setc0000003(int v) __asm__("FUN_0912e884");
    void setc0000004(int v) __asm__("FUN_0912e848");
    void setc0000015(int v) __asm__("FUN_0912e5f0");
    void setc0000016(int v) __asm__("FUN_0912e5b4");
    void notify912aed0(unsigned id) __asm__("FUN_0912aed0");
    void notify912de24(unsigned id) __asm__("FUN_0912de24");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CAMFMTunerPresCtrl::setc0000001(int v)
{
    if (word(356) != 2 || word(224) != v) {
        word(224) = v;
        notify912aed0(0xc0000001);
    }
}

void CAMFMTunerPresCtrl::setc0000003(const int &v)
{
    if (word(360) != 2 || word(228) != v) {
        word(228) = v;
        notify912aed0(0xc0000003);
    }
}

void CAMFMTunerPresCtrl::setc0000005(const int &v)
{
    if (word(368) != 2 || word(236) != v) {
        word(236) = v;
        notify912aed0(0xc0000005);
    }
}

void CAMFMTunerPresCtrl::setc000000a(const int &v)
{
    if (word(372) != 2 || word(240) != v) {
        word(240) = v;
        notify912aed0(0xc000000a);
    }
}

void CAMFMTunerPresCtrl::setc000000c(const int &v)
{
    if (word(448) != 2 || word(264) != v) {
        word(264) = v;
        notify912de24(0xc000000c);
    }
}

void CAMFMTunerPresCtrl::setc000000e(const int &v)
{
    if (word(456) != 2 || word(284) != v) {
        word(284) = v;
        notify912de24(0xc000000e);
    }
}

void CAMFMTunerPresCtrl::setc0000000(const int &v)
{
    if (word(460) != 2 || word(288) != v) {
        word(288) = v;
        notify912de24(0xc0000000);
    }
}

void CAMFMTunerPresCtrl::setc0000003(int v)
{
    if (word(472) != 2 || word(300) != v) {
        word(300) = v;
        notify912de24(0xc0000003);
    }
}

void CAMFMTunerPresCtrl::setc0000004(int v)
{
    if (word(476) != 2 || word(304) != v) {
        word(304) = v;
        notify912de24(0xc0000004);
    }
}

void CAMFMTunerPresCtrl::setc0000015(int v)
{
    if (word(504) != 2 || word(412) != v) {
        word(412) = v;
        notify912de24(0xc0000015);
    }
}

void CAMFMTunerPresCtrl::setc0000016(int v)
{
    if (word(508) != 2 || word(416) != v) {
        word(416) = v;
        notify912de24(0xc0000016);
    }
}
