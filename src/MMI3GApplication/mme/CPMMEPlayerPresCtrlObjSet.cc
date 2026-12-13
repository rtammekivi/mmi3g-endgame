/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

struct CPMMEPlayerPresCtrlT806d7e8 {
    bool eq(const CPMMEPlayerPresCtrlT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CPMMEPlayerPresCtrlT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT81481a8 {
    bool eq(const CPMMEPlayerPresCtrlT81481a8 &v) __asm__("FUN_081481a8");
    int assign(const CPMMEPlayerPresCtrlT81481a8 &v) __asm__("FUN_080d6bd4");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT918327c {
    bool eq(const CPMMEPlayerPresCtrlT918327c &v) __asm__("FUN_0918327c");
    int assign(const CPMMEPlayerPresCtrlT918327c &v) __asm__("FUN_09182fd8");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT91831d8 {
    bool eq(const CPMMEPlayerPresCtrlT91831d8 &v) __asm__("FUN_091831d8");
    int assign(const CPMMEPlayerPresCtrlT91831d8 &v) __asm__("FUN_087acd44");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT9182582 {
    bool eq(const CPMMEPlayerPresCtrlT9182582 &v) __asm__("FUN_09182582");
    int assign(const CPMMEPlayerPresCtrlT9182582 &v) __asm__("FUN_0918253e");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT9183134 {
    bool eq(const CPMMEPlayerPresCtrlT9183134 &v) __asm__("FUN_09183134");
    int assign(const CPMMEPlayerPresCtrlT9183134 &v) __asm__("FUN_08928358");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT879e794 {
    bool eq(const CPMMEPlayerPresCtrlT879e794 &v) __asm__("FUN_0879e794");
    int assign(const CPMMEPlayerPresCtrlT879e794 &v) __asm__("FUN_08780c34");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT9183090 {
    bool eq(const CPMMEPlayerPresCtrlT9183090 &v) __asm__("FUN_09183090");
    int assign(const CPMMEPlayerPresCtrlT9183090 &v) __asm__("FUN_08928458");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlT907754c {
    bool eq(const CPMMEPlayerPresCtrlT907754c &v) __asm__("FUN_0907754c");
    int m_raw[18];
};

class CPMMEPlayerPresCtrl {
public:
    void setc000000f(const CPMMEPlayerPresCtrlT806d7e8 &v) __asm__("FUN_091845ac");
    void setc0000014(const CPMMEPlayerPresCtrlT81481a8 &v) __asm__("FUN_09184648");
    void setc000000c(const CPMMEPlayerPresCtrlT918327c &v) __asm__("FUN_091846e4");
    void setc0000011(const CPMMEPlayerPresCtrlT91831d8 &v) __asm__("FUN_09184834");
    void setc0000001(const CPMMEPlayerPresCtrlT9182582 &v) __asm__("FUN_09184894");
    void setc0000008(const CPMMEPlayerPresCtrlT9183134 &v) __asm__("FUN_09184958");
    void setc0000009(const CPMMEPlayerPresCtrlT879e794 &v) __asm__("FUN_091849b8");
    void setc0000006(const CPMMEPlayerPresCtrlT879e794 &v) __asm__("FUN_09184a18");
    void setc0000003(const CPMMEPlayerPresCtrlT9183090 &v) __asm__("FUN_09184bd0");
    void setc0000010(const CPMMEPlayerPresCtrlT907754c &v) __asm__("FUN_091848f4");
    void notify9183c24(unsigned id) __asm__("FUN_09183c24");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CPMMEPlayerPresCtrlT806d7e8 &obj806d7e8(int off) { return *(CPMMEPlayerPresCtrlT806d7e8 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT81481a8 &obj81481a8(int off) { return *(CPMMEPlayerPresCtrlT81481a8 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT918327c &obj918327c(int off) { return *(CPMMEPlayerPresCtrlT918327c *)((char *)this + off); }
    CPMMEPlayerPresCtrlT91831d8 &obj91831d8(int off) { return *(CPMMEPlayerPresCtrlT91831d8 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT9182582 &obj9182582(int off) { return *(CPMMEPlayerPresCtrlT9182582 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT9183134 &obj9183134(int off) { return *(CPMMEPlayerPresCtrlT9183134 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT879e794 &obj879e794(int off) { return *(CPMMEPlayerPresCtrlT879e794 *)((char *)this + off); }
    CPMMEPlayerPresCtrlT907754c &obj907754c(int off) { return *(CPMMEPlayerPresCtrlT907754c *)((char *)this + off); }
    CPMMEPlayerPresCtrlT9183090 &obj9183090(int off) { return *(CPMMEPlayerPresCtrlT9183090 *)((char *)this + off); }
};

void CPMMEPlayerPresCtrl::setc000000f(const CPMMEPlayerPresCtrlT806d7e8 &v)
{
    if (word(584) != 2 || !obj806d7e8(480).eq(v)) {
        obj806d7e8(480).assign(v);
        notify9183c24(0xc000000f);
    }
}

void CPMMEPlayerPresCtrl::setc0000014(const CPMMEPlayerPresCtrlT81481a8 &v)
{
    if (word(576) != 2 || !obj81481a8(460).eq(v)) {
        obj81481a8(460).assign(v);
        notify9183c24(0xc0000014);
    }
}

void CPMMEPlayerPresCtrl::setc000000c(const CPMMEPlayerPresCtrlT918327c &v)
{
    if (word(568) != 2 || !obj918327c(424).eq(v)) {
        obj918327c(424).assign(v);
        notify9183c24(0xc000000c);
    }
}

void CPMMEPlayerPresCtrl::setc0000011(const CPMMEPlayerPresCtrlT91831d8 &v)
{
    if (word(548) != 2 || !obj91831d8(380).eq(v)) {
        obj91831d8(380).assign(v);
        notify9183c24(0xc0000011);
    }
}

void CPMMEPlayerPresCtrl::setc0000001(const CPMMEPlayerPresCtrlT9182582 &v)
{
    if (word(544) != 2 || !obj9182582(368).eq(v)) {
        obj9182582(368).assign(v);
        notify9183c24(0xc0000001);
    }
}

void CPMMEPlayerPresCtrl::setc0000008(const CPMMEPlayerPresCtrlT9183134 &v)
{
    if (word(536) != 2 || !obj9183134(260).eq(v)) {
        obj9183134(260).assign(v);
        notify9183c24(0xc0000008);
    }
}

void CPMMEPlayerPresCtrl::setc0000010(const CPMMEPlayerPresCtrlT907754c &v)
{
    if (word(540) != 2 || !obj907754c(296).eq(v)) {
        obj907754c(296) = v;
        notify9183c24(0xc0000010);
    }
}

void CPMMEPlayerPresCtrl::setc0000009(const CPMMEPlayerPresCtrlT879e794 &v)
{
    if (word(528) != 2 || !obj879e794(176).eq(v)) {
        obj879e794(176).assign(v);
        notify9183c24(0xc0000009);
    }
}

void CPMMEPlayerPresCtrl::setc0000006(const CPMMEPlayerPresCtrlT879e794 &v)
{
    if (word(524) != 2 || !obj879e794(136).eq(v)) {
        obj879e794(136).assign(v);
        notify9183c24(0xc0000006);
    }
}

void CPMMEPlayerPresCtrl::setc0000003(const CPMMEPlayerPresCtrlT9183090 &v)
{
    if (word(532) != 2 || !obj9183090(216).eq(v)) {
        obj9183090(216).assign(v);
        notify9183c24(0xc0000003);
    }
}
