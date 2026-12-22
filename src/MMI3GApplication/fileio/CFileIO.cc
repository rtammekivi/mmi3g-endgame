/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN7CFileIOC1EPKc=0x086f4e88 _ZN7CFileIOD2Ev=0x086f4ef0 _ZTV7CFileIO=0x095d1df4 */
#pragma interface

#include "CHBTrace.h"
#include "libcImports.h"

struct CFileStatus {
    int m_0[2];
    int m_size;
    int m_c[8];
    unsigned m_mode;
    int m_30[6];
};

int stat(const char *name, CFileStatus *status) __asm__("FUN_0804c55c");
int pclose(void *file) __asm__("FUN_093caea0");

extern const CHBTraceInfo s_closeTrace __asm__("d_09cf5bd8");
extern const CHBTraceInfo s_fileSizeTrace __asm__("d_09cf5c20");
extern const char s_flushFailed[] __asm__("s_095d1ebc");
extern const char s_noStatus[] __asm__("s_095d22bc");

class CFileIO {
public:
    virtual ~CFileIO();
    int isDirectory(const char *name) __asm__("FUN_086f5220");
    bool close() __asm__("FUN_086f4fe4");
    int size(const char *name) __asm__("FUN_086f5820");
    int fileSize() __asm__("FUN_086f5964");

    char m_name[250];
    int m_fd;
    void *m_pipe;
};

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

bool CFileIO::close()
{
    bool ok = false;
    CHBTrace trace(&s_closeTrace);
    if (m_fd >= 0) {
        if (::close(m_fd) >= 0)
            ok = true;
    } else {
        if (m_pipe) {
            if (fflush(m_pipe) != 0)
                trace.info(s_flushFailed);
            ok = true;
            pclose(m_pipe);
        } else {
            ok = true;
        }
    }
    m_fd = -1;
    m_pipe = 0;
    return ok;
}

int CFileIO::fileSize()
{
    int result = -1;
    CHBTrace trace(&s_fileSizeTrace);
    int directory = isDirectory(m_name);
    if (directory >= 0) {
        if (directory == 0) {
            CFileStatus status;
            if (stat(m_name, &status) == 0)
                result = status.m_size;
            else
                trace.error(s_noStatus, m_name);
        } else {
            result = size(m_name);
        }
    }
    return result;
}
