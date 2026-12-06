/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSPHDABTunerEngineeringStub {
public:
    void setc000000e(unsigned char v) __asm__("FUN_0916e278");
    void setc000000f(unsigned char v) __asm__("FUN_0916e23c");
    void setc0000018(unsigned char v) __asm__("FUN_0916df38");
    void setc0000000(unsigned short v) __asm__("FUN_0916defc");
    void setc0000002(unsigned short v) __asm__("FUN_0916de80");
    void setc0000004(unsigned short v) __asm__("FUN_0916de08");
    void notify916d588(unsigned id) __asm__("FUN_0916d588");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned char &f_uc(int off) { return *(unsigned char *)((char *)this + off); }
    unsigned short &f_us(int off) { return *(unsigned short *)((char *)this + off); }
};

void CSPHDABTunerEngineeringStub::setc000000e(unsigned char v)
{
    if (word(372) != 2 || f_uc(136) != v) {
        f_uc(136) = v;
        notify916d588(0xc000000e);
    }
}

void CSPHDABTunerEngineeringStub::setc000000f(unsigned char v)
{
    if (word(376) != 2 || f_uc(137) != v) {
        f_uc(137) = v;
        notify916d588(0xc000000f);
    }
}

void CSPHDABTunerEngineeringStub::setc0000018(unsigned char v)
{
    if (word(436) != 2 || f_uc(324) != v) {
        f_uc(324) = v;
        notify916d588(0xc0000018);
    }
}

void CSPHDABTunerEngineeringStub::setc0000000(unsigned short v)
{
    if (word(440) != 2 || f_us(326) != v) {
        f_us(326) = v;
        notify916d588(0xc0000000);
    }
}

void CSPHDABTunerEngineeringStub::setc0000002(unsigned short v)
{
    if (word(448) != 2 || f_us(332) != v) {
        f_us(332) = v;
        notify916d588(0xc0000002);
    }
}

void CSPHDABTunerEngineeringStub::setc0000004(unsigned short v)
{
    if (word(456) != 2 || f_us(340) != v) {
        f_us(340) = v;
        notify916d588(0xc0000004);
    }
}
