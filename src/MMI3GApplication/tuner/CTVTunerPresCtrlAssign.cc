/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7TVStateC1ERKS_=0x089b09e8 _ZN7TVStateD1Ev=0x089afcd8 _ZN7TVStateaSERKS_=0x089b4644 */

struct TVState {
    int m_0[7];
    TVState(const TVState &o);
    ~TVState();
    void swap(TVState &o) __asm__("FUN_089b4618");
    TVState &operator=(const TVState &o);
};

TVState &TVState::operator=(const TVState &o)
{
    if (this != &o) {
        TVState tmp(o);
        swap(tmp);
    }
    return *this;
}
