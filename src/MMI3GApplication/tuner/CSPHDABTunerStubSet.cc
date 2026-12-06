/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSPHDABTunerStub {
public:
    void setc000000a(const int &v) __asm__("FUN_09169a44");
    void setc000000c(int v) __asm__("FUN_091699cc");
    void setc000000d(const int &v) __asm__("FUN_0916998c");
    void setc000000e(const int &v) __asm__("FUN_0916994c");
    void setc0000014(const int &v) __asm__("FUN_091698d0");
    void setc000000f(const int &v) __asm__("FUN_09169890");
    void setc0000011(const int &v) __asm__("FUN_091697b4");
    void notify9169020(unsigned id) __asm__("FUN_09169020");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CSPHDABTunerStub::setc000000a(const int &v)
{
    if (word(532) != 2 || word(408) != v) {
        word(408) = v;
        notify9169020(0xc000000a);
    }
}

void CSPHDABTunerStub::setc000000c(int v)
{
    if (word(540) != 2 || word(416) != v) {
        word(416) = v;
        notify9169020(0xc000000c);
    }
}

void CSPHDABTunerStub::setc000000d(const int &v)
{
    if (word(544) != 2 || word(420) != v) {
        word(420) = v;
        notify9169020(0xc000000d);
    }
}

void CSPHDABTunerStub::setc000000e(const int &v)
{
    if (word(548) != 2 || word(424) != v) {
        word(424) = v;
        notify9169020(0xc000000e);
    }
}

void CSPHDABTunerStub::setc0000014(const int &v)
{
    if (word(556) != 2 || word(432) != v) {
        word(432) = v;
        notify9169020(0xc0000014);
    }
}

void CSPHDABTunerStub::setc000000f(const int &v)
{
    if (word(560) != 2 || word(436) != v) {
        word(436) = v;
        notify9169020(0xc000000f);
    }
}

void CSPHDABTunerStub::setc0000011(const int &v)
{
    if (word(572) != 2 || word(484) != v) {
        word(484) = v;
        notify9169020(0xc0000011);
    }
}
