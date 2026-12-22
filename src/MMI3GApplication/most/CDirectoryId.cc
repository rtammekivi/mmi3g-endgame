/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CDirectoryIdC1Ev=0x08730794 */

extern char *const emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_0((char *)&emptyString) {}

private:
    char *m_0;
};

class CDirectoryId {
public:
    CDirectoryId();

private:
    unsigned char m_0;
    unsigned char m_1;
    unsigned short m_2;
    CHBString m_4;
    unsigned short m_8;
    unsigned short m_10;
    unsigned short m_12;
};

CDirectoryId::CDirectoryId()
    : m_0(0), m_1(0), m_2(0), m_8(0), m_10(0), m_12(0)
{
}
