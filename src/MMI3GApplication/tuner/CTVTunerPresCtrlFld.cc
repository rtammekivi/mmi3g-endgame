/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CTVTunerPresCtrl {
public:
    void setc000000e(char v) __asm__("FUN_091c0170");
    void setc0000016(unsigned short v) __asm__("FUN_091c0094");
    void setc0000019(char v) __asm__("FUN_091c001c");
    void notify91bf7d4(unsigned id) __asm__("FUN_091bf7d4");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    char &f_sc(int off) { return *(char *)((char *)this + off); }
    unsigned short &f_us(int off) { return *(unsigned short *)((char *)this + off); }
};

void CTVTunerPresCtrl::setc000000e(char v)
{
    if (word(564) != 2 || f_sc(420) != v) {
        f_sc(420) = v;
        notify91bf7d4(0xc000000e);
    }
}

void CTVTunerPresCtrl::setc0000016(unsigned short v)
{
    if (word(576) != 2 || f_us(432) != v) {
        f_us(432) = v;
        notify91bf7d4(0xc0000016);
    }
}

void CTVTunerPresCtrl::setc0000019(char v)
{
    if (word(588) != 2 || f_sc(484) != v) {
        f_sc(484) = v;
        notify91bf7d4(0xc0000019);
    }
}
