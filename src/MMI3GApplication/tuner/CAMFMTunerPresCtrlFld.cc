/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAMFMTunerPresCtrl {
public:
    void setc0000004(unsigned short v) __asm__("FUN_0912b478");
    void setc0000002(unsigned char v) __asm__("FUN_0912e8c0");
    void setc0000010(unsigned char v) __asm__("FUN_0912e7ac");
    void notify912aed0(unsigned id) __asm__("FUN_0912aed0");
    void notify912de24(unsigned id) __asm__("FUN_0912de24");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned char &f_uc(int off) { return *(unsigned char *)((char *)this + off); }
    unsigned short &f_us(int off) { return *(unsigned short *)((char *)this + off); }
};

void CAMFMTunerPresCtrl::setc0000004(unsigned short v)
{
    if (word(364) != 2 || f_us(232) != v) {
        f_us(232) = v;
        notify912aed0(0xc0000004);
    }
}

void CAMFMTunerPresCtrl::setc0000002(unsigned char v)
{
    if (word(468) != 2 || f_uc(296) != v) {
        f_uc(296) = v;
        notify912de24(0xc0000002);
    }
}

void CAMFMTunerPresCtrl::setc0000010(unsigned char v)
{
    if (word(484) != 2 || f_uc(324) != v) {
        f_uc(324) = v;
        notify912de24(0xc0000010);
    }
}
