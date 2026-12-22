/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVersionC1Eiii=0x08084d2c */

class CHBVersion {
public:
    CHBVersion(int major, int minor, int patch);
    ~CHBVersion();

private:
    int m_0[4];
};

class CTVTunerPresCtrl {
public:
    CHBVersion getVersion() __asm__("FUN_089af0d0");
};

CHBVersion CTVTunerPresCtrl::getVersion()
{
    return CHBVersion(5, 1, 0);
}
