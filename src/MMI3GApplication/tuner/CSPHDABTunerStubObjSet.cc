/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSPHDABTunerStubT806d7e8 {
    bool eq(const CSPHDABTunerStubT806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const CSPHDABTunerStubT806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CSPHDABTunerStubT9076842 {
    bool eq(const CSPHDABTunerStubT9076842 &v) __asm__("FUN_09076842");
    int assign(const CSPHDABTunerStubT9076842 &v) __asm__("FUN_09076800");
    char m_raw[16];
};

class CSPHDABTunerStub {
public:
    void setc0000010(const CSPHDABTunerStubT9076842 &v) __asm__("FUN_091697f4");
    void setc0000012(const CSPHDABTunerStubT806d7e8 &v) __asm__("FUN_09169754");
    void notify9169020(unsigned id) __asm__("FUN_09169020");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CSPHDABTunerStubT806d7e8 &obj806d7e8(int off) { return *(CSPHDABTunerStubT806d7e8 *)((char *)this + off); }
    CSPHDABTunerStubT9076842 &obj9076842(int off) { return *(CSPHDABTunerStubT9076842 *)((char *)this + off); }
};

void CSPHDABTunerStub::setc0000010(const CSPHDABTunerStubT9076842 &v)
{
    if (word(568) != 2 || !obj9076842(444).eq(v)) {
        obj9076842(444).assign(v);
        notify9169020(0xc0000010);
    }
}

void CSPHDABTunerStub::setc0000012(const CSPHDABTunerStubT806d7e8 &v)
{
    if (word(576) != 2 || !obj806d7e8(488).eq(v)) {
        obj806d7e8(488).assign(v);
        notify9169020(0xc0000012);
    }
}
