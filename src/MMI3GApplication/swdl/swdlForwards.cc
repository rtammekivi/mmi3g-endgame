/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 */
#include "CASWDLString.h"
#include "libcImports.h"

int compareNames(const CHBString &a, const CHBString &b, int caseSensitive) __asm__("FUN_086e36d8");
int compareNames(const CHBString &a, const CHBString &b, int caseSensitive)
{
    if (caseSensitive)
        return stricmp(a.c_str(), b.c_str());
    return strcmp(a.c_str(), b.c_str());
}

struct CSwdlWriter {
    int flush() __asm__("FUN_086e58c8");
    int flushIfFull() __asm__("FUN_086e592c");
    int m_0[14];
    short m_limit;
    short m_3a[5];
    short m_used;
};

int CSwdlWriter::flushIfFull()
{
    int used = m_used;
    int limit = m_limit;
    if (used >= limit)
        return flush();
    return 1;
}

struct CDiagTarget {
    int send(int id, int data, int size, int flags) __asm__("FUN_086f46cc");
};

struct CPDiagnosis {
    int send(int id, int, int data, int, int size, int flags) __asm__("FUN_086f17e8");
    char m_0[252];
    CDiagTarget *m_target;
};

int CPDiagnosis::send(int id, int, int data, int, int size, int flags)
{
    if (!m_target)
        return 0;
    return m_target->send(id, data, size, flags);
}
