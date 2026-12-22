/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"

#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new[](size_t size);

extern const char s_sharedMemory[] __asm__("s_095ce95c");
extern const char s_tmp[] __asm__("s_095ce968");
extern const char s_dot[] __asm__("d_095ce970");
extern const char s_packedEnding[] __asm__("s_095ce974");

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
int findText(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e37c4");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
void normalize(CASWDLString &path) __asm__("FUN_08686554");

struct CSwdlFile {
    int open(const char *name) __asm__("FUN_086ecde0");
    int read(const char *name, char *data, unsigned size) __asm__("FUN_086ec930");
    int m_0[10];
};

struct CSwdlFlashAccess {
    void openVolatile() __asm__("FUN_086e2cf0");
    void openFlash() __asm__("FUN_086e2d50");
};

class CSwdlFileOutZip {
public:
    virtual void v0();
    virtual int release();
    int open(const CASWDLString &name, int isPlain, int isBinary) __asm__("FUN_086e6970");
    int initialize() __asm__("FUN_086e62b8");
    int blockCount() __asm__("FUN_086e6358");
    int deflate() __asm__("FUN_086e666c");
    int fill() __asm__("FUN_086e66e8");
    CSwdlFile m_file;
    CASWDLString m_name;
    int m_38[5];
    unsigned short m_blockSize;
    char *m_input;
    char *m_output;
    int m_58;
    int m_count;
    int m_60;
    int m_64;
    int m_68;
    char *m_next;
    int m_left;
    int m_74[12];
    int m_isPlain;
    int m_isBinary;
    int m_ac;
    int m_blocks;
    CSwdlFlashAccess m_access;
};

inline int hasOtherEnding(const CASWDLString &name)
{
    return compare(name.mid(name.length() - CASWDLString(s_packedEnding).length()), CASWDLString(s_packedEnding), 1);
}

int CSwdlFileOutZip::open(const CASWDLString &name, int isPlain, int isBinary)
{
    if (!m_name.isEmpty())
        release();
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    if (isVolatile)
        m_access.openVolatile();
    else
        m_access.openFlash();
    CASWDLString path(name);
    normalize(path);
    m_isPlain = isPlain;
    m_isBinary = isBinary;
    m_64 = 0;
    m_68 = 0;
    int isOpen = 0;
    m_58 = 0;
    m_60 = 0;
    if (!m_input)
        m_input = new char[m_blockSize];
    if (!m_output)
        m_output = new char[m_blockSize];
    int isPlainName = 0;
    int hasEnding = findText(path, CASWDLString(s_dot), 0) != -1
        && compare(path.mid(path.length() - CASWDLString(s_packedEnding).length()), CASWDLString(s_packedEnding), 1);
    if (hasEnding)
        isPlainName = 1;
    if (isPlainName)
        m_isPlain = 1;
    if (m_input && m_output) {
        int isOther;
        if (!m_isPlain && (isOther = compare(path.mid(path.length() - CASWDLString(s_packedEnding).length()), CASWDLString(s_packedEnding), 1)))
            assignText(m_name, path + CASWDLString(s_packedEnding));
        else
            assignText(m_name, path);
        if (!m_isBinary && !hasOtherEnding(m_name))
            m_isBinary = 1;
        isOpen = m_file.open(m_name.c_str()) != -1 && initialize();
        if (isOpen) {
            m_blocks = blockCount();
            int count = m_file.read(m_name.c_str(), m_input, m_blockSize);
            if (count == -1) {
                m_count = 0;
                isOpen = 0;
            } else {
                m_count = count;
                if (!m_isPlain && m_isBinary) {
                    m_left = count;
                    m_next = m_input;
                    isOpen = deflate();
                } else if (!m_isBinary && m_isPlain) {
                    m_next = m_input;
                    m_left = m_count;
                    isOpen = fill();
                }
            }
        }
    }
    if (!isOpen)
        release();
    return isOpen;
}
