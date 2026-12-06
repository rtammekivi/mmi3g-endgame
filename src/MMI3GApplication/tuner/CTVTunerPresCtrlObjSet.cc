/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CTVTunerPresCtrlT806d7e8 {
    bool eq(const CTVTunerPresCtrlT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CTVTunerPresCtrlT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CTVTunerPresCtrlT860e960 {
    bool eq(const CTVTunerPresCtrlT860e960 &v) __asm__("FUN_0860e960");
    int assign(const CTVTunerPresCtrlT860e960 &v) __asm__("FUN_0832d5f8");
    char m_raw[16];
};

struct CTVTunerPresCtrlT91bf1cc {
    bool eq(const CTVTunerPresCtrlT91bf1cc &v) __asm__("FUN_091bf1cc");
    int assign(const CTVTunerPresCtrlT91bf1cc &v) __asm__("FUN_091bf6c0");
    char m_raw[16];
};

struct CTVTunerPresCtrlT91bf270 {
    bool eq(const CTVTunerPresCtrlT91bf270 &v) __asm__("FUN_091bf270");
    int assign(const CTVTunerPresCtrlT91bf270 &v) __asm__("FUN_091bf794");
    char m_raw[16];
};

class CTVTunerPresCtrl {
public:
    void setc000000c(const CTVTunerPresCtrlT860e960 &v) __asm__("FUN_091c0324");
    void setc0000009(const CTVTunerPresCtrlT860e960 &v) __asm__("FUN_091c02c4");
    void setc000000f(const CTVTunerPresCtrlT91bf1cc &v) __asm__("FUN_091c01dc");
    void setc0000015(const CTVTunerPresCtrlT806d7e8 &v) __asm__("FUN_091c00d0");
    void setc0000017(const CTVTunerPresCtrlT91bf270 &v) __asm__("FUN_091c0674");
    void notify91bf7d4(unsigned id) __asm__("FUN_091bf7d4");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CTVTunerPresCtrlT806d7e8 &obj806d7e8(int off) { return *(CTVTunerPresCtrlT806d7e8 *)((char *)this + off); }
    CTVTunerPresCtrlT860e960 &obj860e960(int off) { return *(CTVTunerPresCtrlT860e960 *)((char *)this + off); }
    CTVTunerPresCtrlT91bf1cc &obj91bf1cc(int off) { return *(CTVTunerPresCtrlT91bf1cc *)((char *)this + off); }
    CTVTunerPresCtrlT91bf270 &obj91bf270(int off) { return *(CTVTunerPresCtrlT91bf270 *)((char *)this + off); }
};

void CTVTunerPresCtrl::setc000000c(const CTVTunerPresCtrlT860e960 &v)
{
    if (word(536) != 2 || !obj860e960(256).eq(v)) {
        obj860e960(256).assign(v);
        notify91bf7d4(0xc000000c);
    }
}

void CTVTunerPresCtrl::setc0000009(const CTVTunerPresCtrlT860e960 &v)
{
    if (word(540) != 2 || !obj860e960(272).eq(v)) {
        obj860e960(272).assign(v);
        notify91bf7d4(0xc0000009);
    }
}

void CTVTunerPresCtrl::setc000000f(const CTVTunerPresCtrlT91bf1cc &v)
{
    if (word(556) != 2 || !obj91bf1cc(300).eq(v)) {
        obj91bf1cc(300).assign(v);
        notify91bf7d4(0xc000000f);
    }
}

void CTVTunerPresCtrl::setc0000015(const CTVTunerPresCtrlT806d7e8 &v)
{
    if (word(572) != 2 || !obj806d7e8(428).eq(v)) {
        obj806d7e8(428).assign(v);
        notify91bf7d4(0xc0000015);
    }
}

void CTVTunerPresCtrl::setc0000017(const CTVTunerPresCtrlT91bf270 &v)
{
    if (word(580) != 2 || !obj91bf270(436).eq(v)) {
        obj91bf270(436).assign(v);
        notify91bf7d4(0xc0000017);
    }
}
