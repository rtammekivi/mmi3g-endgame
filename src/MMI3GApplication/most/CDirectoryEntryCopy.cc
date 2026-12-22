/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CDirectoryEntryC1ERKS_=0x087220d8 _ZN9CHBBufferC1Ev=0x080642b0 _ZN11CStringListC1Ev=0x08099b5c _ZN8CIntListC1Ev=0x08085636 _ZN7CFieldAC1Ev=0x08073e7c */

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    char *m_0;
};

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

class CIntList {
public:
    CIntList();
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CFieldA {
public:
    CFieldA();
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_080d6bd4");

private:
    int m_0[4];
};

class CDirectoryEntry {
public:
    CDirectoryEntry(const CDirectoryEntry &other);

private:
    CHBString m_0;
    CHBBuffer m_4;
    CStringList m_20;
    CHBBuffer m_36;
    CIntList m_52;
    CHBBuffer m_68;
    char m_84;
    char m_85;
    CStringList m_88;
    CIntList m_104;
    int m_120;
    int m_124;
    CFieldA m_128;
    CHBBuffer m_144;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    CHBString m_184;
    CHBString m_188;
    CHBString m_192;
    CHBString m_196;
};

CDirectoryEntry::CDirectoryEntry(const CDirectoryEntry &other)
{
    *this = other;
}
