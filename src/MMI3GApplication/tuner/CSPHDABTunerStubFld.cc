/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSPHDABTunerStub {
public:
    void setc000000b(unsigned char v) __asm__("FUN_09169a08");
    void setc0000013(unsigned short v) __asm__("FUN_09169910");
    void setc0000015(unsigned short v) __asm__("FUN_09169854");
    void notify9169020(unsigned id) __asm__("FUN_09169020");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned char &f_uc(int off) { return *(unsigned char *)((char *)this + off); }
    unsigned short &f_us(int off) { return *(unsigned short *)((char *)this + off); }
};

void CSPHDABTunerStub::setc000000b(unsigned char v)
{
    if (word(536) != 2 || f_uc(412) != v) {
        f_uc(412) = v;
        notify9169020(0xc000000b);
    }
}

void CSPHDABTunerStub::setc0000013(unsigned short v)
{
    if (word(552) != 2 || f_us(428) != v) {
        f_us(428) = v;
        notify9169020(0xc0000013);
    }
}

void CSPHDABTunerStub::setc0000015(unsigned short v)
{
    if (word(564) != 2 || f_us(440) != v) {
        f_us(440) = v;
        notify9169020(0xc0000015);
    }
}
