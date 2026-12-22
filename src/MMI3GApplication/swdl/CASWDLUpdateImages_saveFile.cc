/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 _ZN8CSwdlCrcC1Ei=0x08c7cd80 _ZN8CSwdlCrcD1Ev=0x08c7cdc0 _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"

extern const char s_fileMark[] __asm__("s_095cc748");

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int control(int command, unsigned address, unsigned size, const void *data) __asm__("FUN_086ded08");
    int m_0[2];
};

class CSwdlCrc {
public:
    CSwdlCrc(int kind);
    ~CSwdlCrc();
    void update(unsigned char byte) __asm__("FUN_08c7cdf4");
    int m_0[2];
    unsigned m_value;
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int size(const CASWDLString &name) __asm__("FUN_086e7778");
    int open(const CASWDLString &name, int mode, int isBinary) __asm__("FUN_086e6970");
    int isComplete() __asm__("FUN_086e6e38");
    int read(char *data, int size, unsigned *count) __asm__("FUN_086e6dc8");
    int m_0[50];
};

struct CASWDLUpdateImages {
    int saveFile(const CASWDLString &name, unsigned address) __asm__("FUN_086db300");
};

int CASWDLUpdateImages::saveFile(const CASWDLString &name, unsigned address)
{
    CASWDLString mark(s_fileMark);
    CSwdlFlash flash;
    if (flash.control(12, address, mark.length(), mark.c_str()))
        return -1;
    unsigned position = address + mark.length() + 1;
    if (flash.control(12, position, name.length(), name.c_str()))
        return -1;
    position += name.length() + 1;
    CSwdlFileOutZip file;
    unsigned size = file.size(name);
    if (flash.control(12, position, 4, &size))
        return -1;
    position += 4;
    if (!file.open(name, 1, 1))
        return -1;
    char data[10000];
    CSwdlCrc crc(1);
    while (!file.isComplete()) {
        unsigned count = 0;
        if (!file.read(data, sizeof(data), &count))
            return -1;
        if (flash.control(12, position, count, data))
            return -1;
        position += count;
        for (unsigned i = 0; i < count; i++)
            crc.update(data[i]);
    }
    unsigned sum = crc.m_value;
    if (flash.control(12, position, 4, &sum))
        return -1;
    position += 4;
    return position - address;
}
