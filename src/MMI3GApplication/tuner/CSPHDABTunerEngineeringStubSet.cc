/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CSPHDABTunerEngineeringStub {
public:
    void setc0000006(int v) __asm__("FUN_0916e15c");
    void setc0000007(int v) __asm__("FUN_0916e120");
    void setc0000009(int v) __asm__("FUN_0916e0e4");
    void setc0000008(int v) __asm__("FUN_0916e0a8");
    void setc0000013(const int &v) __asm__("FUN_0916e068");
    void setc0000014(int v) __asm__("FUN_0916e004");
    void setc0000001(const int &v) __asm__("FUN_0916debc");
    void setc0000003(int v) __asm__("FUN_0916de44");
    void notify916d588(unsigned id) __asm__("FUN_0916d588");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CSPHDABTunerEngineeringStub::setc0000006(int v)
{
    if (word(396) != 2 || word(188) != v) {
        word(188) = v;
        notify916d588(0xc0000006);
    }
}

void CSPHDABTunerEngineeringStub::setc0000007(int v)
{
    if (word(400) != 2 || word(192) != v) {
        word(192) = v;
        notify916d588(0xc0000007);
    }
}

void CSPHDABTunerEngineeringStub::setc0000009(int v)
{
    if (word(404) != 2 || word(196) != v) {
        word(196) = v;
        notify916d588(0xc0000009);
    }
}

void CSPHDABTunerEngineeringStub::setc0000008(int v)
{
    if (word(408) != 2 || word(200) != v) {
        word(200) = v;
        notify916d588(0xc0000008);
    }
}

void CSPHDABTunerEngineeringStub::setc0000013(const int &v)
{
    if (word(412) != 2 || word(204) != v) {
        word(204) = v;
        notify916d588(0xc0000013);
    }
}

void CSPHDABTunerEngineeringStub::setc0000014(int v)
{
    if (word(420) != 2 || word(216) != v) {
        word(216) = v;
        notify916d588(0xc0000014);
    }
}

void CSPHDABTunerEngineeringStub::setc0000001(const int &v)
{
    if (word(444) != 2 || word(328) != v) {
        word(328) = v;
        notify916d588(0xc0000001);
    }
}

void CSPHDABTunerEngineeringStub::setc0000003(int v)
{
    if (word(452) != 2 || word(336) != v) {
        word(336) = v;
        notify916d588(0xc0000003);
    }
}
