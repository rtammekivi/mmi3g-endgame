/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CDirectoryStateC1ERKS_=0x0872dca8 _ZN7CFieldAC1Ev=0x0860a714 _ZN11CStringListC1Ev=0x08099b5c _ZN7CFieldBC1Ev=0x08728158 _ZN9CHBBufferC1Ev=0x080642b0 _ZN8CIntListC1Ev=0x08085636 */

class CFieldA {
public:
    CFieldA();
    CFieldA &operator=(const CFieldA &other) __asm__("FUN_0872ac54");

private:
    int m_0[5];
};

class CStringList {
public:
    CStringList();
    CStringList &operator=(const CStringList &other) __asm__("FUN_0832d5f8");

private:
    int m_0[4];
};

class CFieldB {
public:
    CFieldB();
    CFieldB &operator=(const CFieldB &other) __asm__("FUN_08728218");

private:
    int m_0[9];
};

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

class CIntList {
public:
    CIntList();
    CIntList &operator=(const CIntList &other) __asm__("FUN_08086194");

private:
    int m_0[4];
};

class CDirectoryState {
public:
    CDirectoryState(const CDirectoryState &other);

private:
    CFieldA m_0;
    CStringList m_20;
    CStringList m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    CFieldB m_76;
    CHBString m_112;
    CFieldB m_116;
    char m_152;
    CStringList m_156;
    CHBString m_172;
    int m_176;
    CHBString m_180;
    CHBBuffer m_184;
    int m_200;
    int m_204;
    char m_208;
    CHBBuffer m_212;
    CHBBuffer m_228;
    int m_244;
    int m_248;
    CHBString m_252;
    int m_256;
    int m_260;
    CHBString m_264;
    CIntList m_268;
    int m_284;
    int m_288;
    int m_292;
    int m_296;
    int m_300;
    CHBString m_304;
    int m_308;
    int m_312;
    long long m_316;
    long long m_324;
    long long m_332;
};

CDirectoryState::CDirectoryState(const CDirectoryState &other)
{
    *this = other;
}
