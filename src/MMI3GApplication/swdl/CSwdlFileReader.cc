/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "libcImports.h"

struct CSwdlFileName {
    int prepare(const char *name, int from, int size) __asm__("FUN_086ec8d8");
    int read(const char *name, unsigned char *data, int size) __asm__("FUN_086ec9b4");
    int copy(const char *from, const char *to) __asm__("FUN_086ec338");
    int m_0[10];
};

class CSwdlFileReader {
public:
    virtual void v0();
    virtual void v1();
    virtual int put(const unsigned char *data) const;
    virtual int putByte(unsigned char value);
    virtual void v4();
    virtual void v5();
    virtual int putCount(int count);

    int putAll(const unsigned char *data, int size, int *done) __asm__("FUN_086e6dc8");
    int putList(const struct CByteList &list) __asm__("FUN_086e46d4");

    CSwdlFileName m_file;
    CASWDLString m_name;
    int m_38;
    int m_3c[3];
    int m_isOpen;
};

int CSwdlFileReader::putAll(const unsigned char *data, int size, int *done)
{
    int result = 1;
    if (data && !m_name.isEmpty()) {
        *done = 0;
        for (int i = 0; i < size; i++) {
            if (!put(data + i))
                break;
            ++*done;
        }
    } else {
        result = 0;
    }
    return result;
}

struct CByteList {
    int size() const __asm__("FUN_08698360");
    unsigned char *at(int index) const __asm__("FUN_0869f558");
};

int CSwdlFileReader::putList(const CByteList &list)
{
    int size = list.size();
    if (!putCount(size))
        return 0;
    for (int i = 0; i < size; i++) {
        if (!putByte(*list.at(i)))
            return 0;
    }
    return 1;
}
