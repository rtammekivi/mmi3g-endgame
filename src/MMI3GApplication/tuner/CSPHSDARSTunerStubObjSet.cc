/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSPHSDARSTunerStubT907a730 {
    bool eq(const CSPHSDARSTunerStubT907a730 &v) __asm__("FUN_0907a730");
    int assign(const CSPHSDARSTunerStubT907a730 &v) __asm__("FUN_0907a6d8");
    char m_raw[16];
};

class CSPHSDARSTunerStub {
public:
    void setc0000003(const CSPHSDARSTunerStubT907a730 &v) __asm__("FUN_091a2390");
    void notify91a1ee0(unsigned id) __asm__("FUN_091a1ee0");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CSPHSDARSTunerStubT907a730 &obj907a730(int off) { return *(CSPHSDARSTunerStubT907a730 *)((char *)this + off); }
};

void CSPHSDARSTunerStub::setc0000003(const CSPHSDARSTunerStubT907a730 &v)
{
    if (word(352) != 2 || !obj907a730(212).eq(v)) {
        obj907a730(212).assign(v);
        notify91a1ee0(0xc0000003);
    }
}
