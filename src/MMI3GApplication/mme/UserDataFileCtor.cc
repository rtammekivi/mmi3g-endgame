/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1Ej=0x08079034 _ZN10CUdFileMapC1ERK9CHBStringj=0x087f2ad0 _ZN12UserDataFileC1Ej=0x087f2d80 _ZTV12UserDataFile=0x09637e7c */
#pragma interface
#define CHBSTRING_IMPL
#include "CHBTrace.h"
#include "CHBString.h"

class CUdFileMap {
public:
    CUdFileMap(const CHBString &def, unsigned capacity);
    char m_data[48];
};

extern const char udSeparator[] __asm__("s_09637f78");
extern const char udNull[] __asm__("s_09637f84");
extern const char msgUdfCtor[] __asm__("s_09637f8c");

class UserDataFile {
public:
    UserDataFile(unsigned capacity);
    virtual ~UserDataFile();
    CHBString m_4;
    CHBString m_8;
    CUdFileMap m_map;
    CHBString m_60;
    CHBString m_64;
};

UserDataFile::UserDataFile(unsigned capacity)
    : m_4((const char *)0x09637f74), m_8(udSeparator), m_map(CHBString(udNull), capacity), m_60(256u), m_64(256u)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    trace.info(msgUdfCtor, capacity);
}
