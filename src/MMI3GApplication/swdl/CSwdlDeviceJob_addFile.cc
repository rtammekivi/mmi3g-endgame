/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN8CSwdlCrcC1Ei=0x08c7cd80 _ZN8CSwdlCrcD1Ev=0x08c7cdc0 _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN12CSwdlFileOutD1Ev=0x086e5bfc */
#include "CASWDLString.h"

class CSwdlCrc {
public:
    CSwdlCrc(int kind);
    ~CSwdlCrc();
    void update(unsigned char byte) __asm__("FUN_08c7cdf4");
    int m_0[2];
    int m_value;
};

class CSwdlFileOut {
public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    int createPath(const CASWDLString &name) __asm__("FUN_086e4618");
    int open(const CASWDLString &name, int mode) __asm__("FUN_086e5588");
    int write(const char *data, unsigned size) __asm__("FUN_086e4a60");
    int close() __asm__("FUN_086e5ac0");
    int m_0[40];
};

class CSwdlBuffer {
public:
    char *data() __asm__("FUN_0860aaf0");
};

int readNumber(CSwdlBuffer &buffer, int at) __asm__("FUN_086df120");

struct CSwdlDeviceJob {
    int addFile(const CASWDLString &name, const CASWDLString &path, unsigned *at, CSwdlBuffer &buffer) __asm__("FUN_086db870");
};

int CSwdlDeviceJob::addFile(const CASWDLString &name, const CASWDLString &path, unsigned *at, CSwdlBuffer &buffer)
{
    *at += name.length() + 1;
    unsigned size = readNumber(buffer, *at);
    *at += 4;
    CSwdlCrc crc(1);
    for (unsigned i = 0; i < size; i++) {
        const char *data = buffer.data() + *at;
        crc.update(data[i]);
    }
    if (crc.m_value != readNumber(buffer, *at + size))
        return 0;
    CSwdlFileOut file;
    file.createPath(path);
    if (!file.open(path, 1) || !file.write(buffer.data() + *at, size) || !file.close())
        return 0;
    *at += size + 4;
    return 1;
}
