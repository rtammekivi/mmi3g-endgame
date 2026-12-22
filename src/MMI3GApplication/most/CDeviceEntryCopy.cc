/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDeviceEntryC1ERKS_=0x08724b68 _ZN9CHBBufferC1Ev=0x080642b0 _ZN11CStringListC1Ev=0x08099b5c */

class CHBBuffer {
public:
    CHBBuffer();
    CHBBuffer &operator=(const CHBBuffer &other) __asm__("FUN_080b1208");

private:
    int m_0[4];
};

class CStringList {
public:
    CStringList();
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char *m_0;
};

class CDeviceEntry {
public:
    CDeviceEntry(const CDeviceEntry &other);

private:
    CHBBuffer m_0;
    CStringList m_16;
    short m_32;
    int m_36;
    CHBString m_40;
    CHBString m_44;
    int m_48;
    CHBString m_52;
    int m_56;
    CStringList m_60;
    int m_76;
    short m_80;
    CStringList m_84;
    CStringList m_100;
    CHBBuffer m_116;
    int m_132;
    CHBString m_136;
    CHBString m_140;
    CHBString m_144;
    char m_148;
    int m_152;
};

CDeviceEntry::CDeviceEntry(const CDeviceEntry &other)
{
    *this = other;
}
