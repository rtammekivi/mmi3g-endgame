/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPMMEPlayerDVDCtrlPos {
    int m_a;
    int m_b;
};

class CPMMEPlayerDVDCtrl {
public:
    void start_087b9950(const CPMMEPlayerDVDCtrlPos &pos) __asm__("FUN_087b9950");
    void apply_087b95ec(const CPMMEPlayerDVDCtrlPos &pos) __asm__("FUN_087b95ec");

private:
    int &word(int off) { return *(int *)((char *)this + off); }
};

void CPMMEPlayerDVDCtrl::start_087b9950(const CPMMEPlayerDVDCtrlPos &pos)
{
    word(0x3a0) = 1;
    CPMMEPlayerDVDCtrlPos p = pos;
    apply_087b95ec(p);
}
