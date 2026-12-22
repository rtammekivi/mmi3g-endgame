/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"

extern const CHBTraceInfo s_directoryTrace __asm__("d_09cf5c08");
extern const char s_noName[] __asm__("s_095d1f70");

struct CFileStatus {
    int m_0[11];
    unsigned m_mode;
    int m_30[6];
};

int fileStatus(const char *name, CFileStatus *status) __asm__("FUN_0804c55c");

struct CFileIO {
    int isDirectory(const char *name) __asm__("FUN_086f5220");
};

int CFileIO::isDirectory(const char *name)
{
    CHBTrace trace(&s_directoryTrace);
    int result = -1;
    if (!name) {
        trace.error(s_noName);
        return -1;
    }
    CFileStatus status;
    if (fileStatus(name, &status) == 0)
        result = (status.m_mode & 0x4000) != 0;
    return result;
}
