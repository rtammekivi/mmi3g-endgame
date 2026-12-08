/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPMMEMediaRecorderPresCtrlT806d7e8 {
    bool eq(const CPMMEMediaRecorderPresCtrlT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CPMMEMediaRecorderPresCtrlT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT879e794 {
    bool eq(const CPMMEMediaRecorderPresCtrlT879e794 &v) __asm__("FUN_0879e794");
    int assign(const CPMMEMediaRecorderPresCtrlT879e794 &v) __asm__("FUN_08780c34");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT9183090 {
    bool eq(const CPMMEMediaRecorderPresCtrlT9183090 &v) __asm__("FUN_09183090");
    int assign(const CPMMEMediaRecorderPresCtrlT9183090 &v) __asm__("FUN_08928458");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918ecc4 {
    bool eq(const CPMMEMediaRecorderPresCtrlT918ecc4 &v) __asm__("FUN_0918ecc4");
    int assign(const CPMMEMediaRecorderPresCtrlT918ecc4 &v) __asm__("FUN_0918ec96");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918ed4e {
    bool eq(const CPMMEMediaRecorderPresCtrlT918ed4e &v) __asm__("FUN_0918ed4e");
    int assign(const CPMMEMediaRecorderPresCtrlT918ed4e &v) __asm__("FUN_0918ed14");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918ede6 {
    bool eq(const CPMMEMediaRecorderPresCtrlT918ede6 &v) __asm__("FUN_0918ede6");
    int assign(const CPMMEMediaRecorderPresCtrlT918ede6 &v) __asm__("FUN_0918edb4");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918ee88 {
    bool eq(const CPMMEMediaRecorderPresCtrlT918ee88 &v) __asm__("FUN_0918ee88");
    int assign(const CPMMEMediaRecorderPresCtrlT918ee88 &v) __asm__("FUN_0918ee58");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918ef28 {
    bool eq(const CPMMEMediaRecorderPresCtrlT918ef28 &v) __asm__("FUN_0918ef28");
    int assign(const CPMMEMediaRecorderPresCtrlT918ef28 &v) __asm__("FUN_0918eee0");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlT918efae {
    bool eq(const CPMMEMediaRecorderPresCtrlT918efae &v) __asm__("FUN_0918efae");
    int assign(const CPMMEMediaRecorderPresCtrlT918efae &v) __asm__("FUN_0918ef7c");
    char m_raw[16];
};

class CPMMEMediaRecorderPresCtrl {
public:
    void setc0000001(const CPMMEMediaRecorderPresCtrlT9183090 &v) __asm__("FUN_09190870");
    void setc0000000(const CPMMEMediaRecorderPresCtrlT918ecc4 &v) __asm__("FUN_09190778");
    void setc0000004(const CPMMEMediaRecorderPresCtrlT879e794 &v) __asm__("FUN_09190718");
    void setc0000009(const CPMMEMediaRecorderPresCtrlT918ed4e &v) __asm__("FUN_091905c8");
    void setc000000a(const CPMMEMediaRecorderPresCtrlT806d7e8 &v) __asm__("FUN_09190568");
    void setc000000b(const CPMMEMediaRecorderPresCtrlT806d7e8 &v) __asm__("FUN_09190508");
    void setc000000c(const CPMMEMediaRecorderPresCtrlT918ede6 &v) __asm__("FUN_091904a8");
    void setc000000d(const CPMMEMediaRecorderPresCtrlT918ee88 &v) __asm__("FUN_09190448");
    void setc000000e(const CPMMEMediaRecorderPresCtrlT918ef28 &v) __asm__("FUN_091903e8");
    void setc000000f(const CPMMEMediaRecorderPresCtrlT918efae &v) __asm__("FUN_09190388");
    void notify918fd04(unsigned id) __asm__("FUN_0918fd04");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT806d7e8 &obj806d7e8(int off) { return *(CPMMEMediaRecorderPresCtrlT806d7e8 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT879e794 &obj879e794(int off) { return *(CPMMEMediaRecorderPresCtrlT879e794 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT9183090 &obj9183090(int off) { return *(CPMMEMediaRecorderPresCtrlT9183090 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918ecc4 &obj918ecc4(int off) { return *(CPMMEMediaRecorderPresCtrlT918ecc4 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918ed4e &obj918ed4e(int off) { return *(CPMMEMediaRecorderPresCtrlT918ed4e *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918ede6 &obj918ede6(int off) { return *(CPMMEMediaRecorderPresCtrlT918ede6 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918ee88 &obj918ee88(int off) { return *(CPMMEMediaRecorderPresCtrlT918ee88 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918ef28 &obj918ef28(int off) { return *(CPMMEMediaRecorderPresCtrlT918ef28 *)((char *)this + off); }
    CPMMEMediaRecorderPresCtrlT918efae &obj918efae(int off) { return *(CPMMEMediaRecorderPresCtrlT918efae *)((char *)this + off); }
};

void CPMMEMediaRecorderPresCtrl::setc0000001(const CPMMEMediaRecorderPresCtrlT9183090 &v)
{
    if (word(400) != 2 || !obj9183090(144).eq(v)) {
        obj9183090(144).assign(v);
        notify918fd04(0xc0000001);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000000(const CPMMEMediaRecorderPresCtrlT918ecc4 &v)
{
    if (word(408) != 2 || !obj918ecc4(192).eq(v)) {
        obj918ecc4(192).assign(v);
        notify918fd04(0xc0000000);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000004(const CPMMEMediaRecorderPresCtrlT879e794 &v)
{
    if (word(412) != 2 || !obj879e794(204).eq(v)) {
        obj879e794(204).assign(v);
        notify918fd04(0xc0000004);
    }
}

void CPMMEMediaRecorderPresCtrl::setc0000009(const CPMMEMediaRecorderPresCtrlT918ed4e &v)
{
    if (word(432) != 2 || !obj918ed4e(260).eq(v)) {
        obj918ed4e(260).assign(v);
        notify918fd04(0xc0000009);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000a(const CPMMEMediaRecorderPresCtrlT806d7e8 &v)
{
    if (word(436) != 2 || !obj806d7e8(284).eq(v)) {
        obj806d7e8(284).assign(v);
        notify918fd04(0xc000000a);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000b(const CPMMEMediaRecorderPresCtrlT806d7e8 &v)
{
    if (word(440) != 2 || !obj806d7e8(288).eq(v)) {
        obj806d7e8(288).assign(v);
        notify918fd04(0xc000000b);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000c(const CPMMEMediaRecorderPresCtrlT918ede6 &v)
{
    if (word(444) != 2 || !obj918ede6(292).eq(v)) {
        obj918ede6(292).assign(v);
        notify918fd04(0xc000000c);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000d(const CPMMEMediaRecorderPresCtrlT918ee88 &v)
{
    if (word(448) != 2 || !obj918ee88(308).eq(v)) {
        obj918ee88(308).assign(v);
        notify918fd04(0xc000000d);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000e(const CPMMEMediaRecorderPresCtrlT918ef28 &v)
{
    if (word(452) != 2 || !obj918ef28(340).eq(v)) {
        obj918ef28(340).assign(v);
        notify918fd04(0xc000000e);
    }
}

void CPMMEMediaRecorderPresCtrl::setc000000f(const CPMMEMediaRecorderPresCtrlT918efae &v)
{
    if (word(456) != 2 || !obj918efae(372).eq(v)) {
        obj918efae(372).assign(v);
        notify918fd04(0xc000000f);
    }
}
