/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CPMMEMediaRecorderPresCtrl {
public:
    void setc0000005(int v) __asm__("FUN_091907d8");
    void setc0000002(int v) __asm__("FUN_091906dc");
    void setc0000006(int v) __asm__("FUN_091906a0");
    void setc0000007(int v) __asm__("FUN_09190664");
    void setc0000008(int v) __asm__("FUN_09190628");
    void setc0000010(const int &v) __asm__("FUN_09190348");
    void setc0000011(int v) __asm__("FUN_0919030c");
    void notify918fd04(unsigned id) __asm__("FUN_0918fd04");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CPMMEMediaRecorderPresCtrl::setc0000005(int v)
{
    if (word(404) != 2 || word(188) != v) {
        word(188) = v;
        notify918fd04(0xc0000005);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000002(int v)
{
    if (word(416) != 2 || word(244) != v) {
        word(244) = v;
        notify918fd04(0xc0000002);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000006(int v)
{
    if (word(420) != 2 || word(248) != v) {
        word(248) = v;
        notify918fd04(0xc0000006);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000007(int v)
{
    if (word(424) != 2 || word(252) != v) {
        word(252) = v;
        notify918fd04(0xc0000007);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000008(int v)
{
    if (word(428) != 2 || word(256) != v) {
        word(256) = v;
        notify918fd04(0xc0000008);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000010(const int &v)
{
    if (word(460) != 2 || word(388) != v) {
        word(388) = v;
        notify918fd04(0xc0000010);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000011(int v)
{
    if (word(464) != 2 || word(392) != v) {
        word(392) = v;
        notify918fd04(0xc0000011);
    }
}
