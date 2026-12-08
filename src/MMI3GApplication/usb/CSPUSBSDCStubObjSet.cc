/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CSPUSBSDCStubT89c247c {
    bool eq(const CSPUSBSDCStubT89c247c &v) __asm__("FUN_089c247c");
    int assign(const CSPUSBSDCStubT89c247c &v) __asm__("FUN_089be410");
    char m_raw[16];
};

class CSPUSBSDCStub {
public:
    void setc0000002(const CSPUSBSDCStubT89c247c &v) __asm__("FUN_089c2b40");
    void notify89c28f4(unsigned id) __asm__("FUN_089c28f4");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
    CSPUSBSDCStubT89c247c &obj89c247c(int off) { return *(CSPUSBSDCStubT89c247c *)((char *)this + off); }
};

void CSPUSBSDCStub::setc0000002(const CSPUSBSDCStubT89c247c &v)
{
    if (word(216) != 2 || !obj89c247c(132).eq(v)) {
        obj89c247c(132).assign(v);
        notify89c28f4(0xc0000002);
    }
}
