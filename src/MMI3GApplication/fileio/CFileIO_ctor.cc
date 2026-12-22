/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN7CFileIOC1EPKc=0x086f4e88 _ZN7CFileIOD0Ev=0x086f4f40 _ZTV7CFileIO=0x095d1df4 */
#pragma interface

#include "libcImports.h"

class CFileIO {
public:
    CFileIO(const char *name);
    virtual ~CFileIO();

    char m_name[250];
    int m_fd;
    void *m_pipe;
};

CFileIO::CFileIO(const char *name)
    : m_fd(-1), m_pipe(0)
{
    memset(m_name, 0, sizeof(m_name));
    if (name)
        memcpy(m_name, name, strlen(name));
}

CFileIO::~CFileIO()
{
    if (m_fd >= 0) {
        ::close(m_fd);
        m_fd = -1;
    }
    if (m_pipe) {
        fflush(m_pipe);
        fclose(m_pipe);
    }
}
