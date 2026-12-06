/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CAMFMTunerPresCtrlT806d7e8 {
    bool eq(const CAMFMTunerPresCtrlT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CAMFMTunerPresCtrlT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9073940 {
    bool eq(const CAMFMTunerPresCtrlT9073940 &v) __asm__("FUN_09073940");
    int assign(const CAMFMTunerPresCtrlT9073940 &v) __asm__("FUN_09073b14");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9073bfc {
    bool eq(const CAMFMTunerPresCtrlT9073bfc &v) __asm__("FUN_09073bfc");
    int assign(const CAMFMTunerPresCtrlT9073bfc &v) __asm__("FUN_09073eb0");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9074c28 {
    bool eq(const CAMFMTunerPresCtrlT9074c28 &v) __asm__("FUN_09074c28");
    int assign(const CAMFMTunerPresCtrlT9074c28 &v) __asm__("FUN_09074cdc");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9074d2e {
    bool eq(const CAMFMTunerPresCtrlT9074d2e &v) __asm__("FUN_09074d2e");
    int assign(const CAMFMTunerPresCtrlT9074d2e &v) __asm__("FUN_09074db0");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9074df0 {
    bool eq(const CAMFMTunerPresCtrlT9074df0 &v) __asm__("FUN_09074df0");
    int assign(const CAMFMTunerPresCtrlT9074df0 &v) __asm__("FUN_09074f9e");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlT9075024 {
    bool eq(const CAMFMTunerPresCtrlT9075024 &v) __asm__("FUN_09075024");
    int assign(const CAMFMTunerPresCtrlT9075024 &v) __asm__("FUN_09075076");
    char m_raw[16];
};

class CAMFMTunerPresCtrl {
public:
    void setc000000b(const CAMFMTunerPresCtrlT9073940 &v) __asm__("FUN_0912b398");
    void setc000000c(const CAMFMTunerPresCtrlT9073bfc &v) __asm__("FUN_0912b338");
    void setc0000001(const CAMFMTunerPresCtrlT806d7e8 &v) __asm__("FUN_0912e8fc");
    void setc000000f(const CAMFMTunerPresCtrlT9075024 &v) __asm__("FUN_0912e7e8");
    void setc0000011(const CAMFMTunerPresCtrlT9074c28 &v) __asm__("FUN_0912e74c");
    void setc0000012(const CAMFMTunerPresCtrlT806d7e8 &v) __asm__("FUN_0912e6ec");
    void setc0000013(const CAMFMTunerPresCtrlT9074df0 &v) __asm__("FUN_0912e68c");
    void setc0000014(const CAMFMTunerPresCtrlT9074d2e &v) __asm__("FUN_0912e62c");
    void notify912aed0(unsigned id) __asm__("FUN_0912aed0");
    void notify912de24(unsigned id) __asm__("FUN_0912de24");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CAMFMTunerPresCtrlT806d7e8 &obj806d7e8(int off) { return *(CAMFMTunerPresCtrlT806d7e8 *)((char *)this + off); }
    CAMFMTunerPresCtrlT9073940 &obj9073940(int off) { return *(CAMFMTunerPresCtrlT9073940 *)((char *)this + off); }
    CAMFMTunerPresCtrlT9073bfc &obj9073bfc(int off) { return *(CAMFMTunerPresCtrlT9073bfc *)((char *)this + off); }
    CAMFMTunerPresCtrlT9074c28 &obj9074c28(int off) { return *(CAMFMTunerPresCtrlT9074c28 *)((char *)this + off); }
    CAMFMTunerPresCtrlT9074d2e &obj9074d2e(int off) { return *(CAMFMTunerPresCtrlT9074d2e *)((char *)this + off); }
    CAMFMTunerPresCtrlT9074df0 &obj9074df0(int off) { return *(CAMFMTunerPresCtrlT9074df0 *)((char *)this + off); }
    CAMFMTunerPresCtrlT9075024 &obj9075024(int off) { return *(CAMFMTunerPresCtrlT9075024 *)((char *)this + off); }
};

void CAMFMTunerPresCtrl::setc000000b(const CAMFMTunerPresCtrlT9073940 &v)
{
    if (word(376) != 2 || !obj9073940(244).eq(v)) {
        obj9073940(244).assign(v);
        notify912aed0(0xc000000b);
    }
}

void CAMFMTunerPresCtrl::setc000000c(const CAMFMTunerPresCtrlT9073bfc &v)
{
    if (word(380) != 2 || !obj9073bfc(272).eq(v)) {
        obj9073bfc(272).assign(v);
        notify912aed0(0xc000000c);
    }
}

void CAMFMTunerPresCtrl::setc0000001(const CAMFMTunerPresCtrlT806d7e8 &v)
{
    if (word(464) != 2 || !obj806d7e8(292).eq(v)) {
        obj806d7e8(292).assign(v);
        notify912de24(0xc0000001);
    }
}

void CAMFMTunerPresCtrl::setc000000f(const CAMFMTunerPresCtrlT9075024 &v)
{
    if (word(480) != 2 || !obj9075024(308).eq(v)) {
        obj9075024(308).assign(v);
        notify912de24(0xc000000f);
    }
}

void CAMFMTunerPresCtrl::setc0000011(const CAMFMTunerPresCtrlT9074c28 &v)
{
    if (word(488) != 2 || !obj9074c28(328).eq(v)) {
        obj9074c28(328).assign(v);
        notify912de24(0xc0000011);
    }
}

void CAMFMTunerPresCtrl::setc0000012(const CAMFMTunerPresCtrlT806d7e8 &v)
{
    if (word(492) != 2 || !obj806d7e8(356).eq(v)) {
        obj806d7e8(356).assign(v);
        notify912de24(0xc0000012);
    }
}

void CAMFMTunerPresCtrl::setc0000013(const CAMFMTunerPresCtrlT9074df0 &v)
{
    if (word(496) != 2 || !obj9074df0(360).eq(v)) {
        obj9074df0(360).assign(v);
        notify912de24(0xc0000013);
    }
}

void CAMFMTunerPresCtrl::setc0000014(const CAMFMTunerPresCtrlT9074d2e &v)
{
    if (word(500) != 2 || !obj9074d2e(400).eq(v)) {
        obj9074d2e(400).assign(v);
        notify912de24(0xc0000014);
    }
}
