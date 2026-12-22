/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#pragma interface

#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_writeTrace __asm__("d_09cf5bcc");
extern const CHBTraceInfo s_deleteTrace __asm__("d_09cf5c2c");
extern const char s_writeError[] __asm__("s_095d1ee4");
extern const char s_deleteError[] __asm__("s_095d236c");
int write(int fd, const void *data, int size) __asm__("FUN_0804a72c");
int fwrite(const void *data, int size, int count, void *file) __asm__("FUN_0804c5e8");
int chmod(const char *name, int mode) __asm__("FUN_0804a320");
int unlink(const char *name) __asm__("FUN_08049c04");
int *errorNumber() __asm__("FUN_0804acc0");
const char *errorText(int error) __asm__("FUN_080491bc");

class CFileIO {
public:
    virtual ~CFileIO();
    int isDirectory(const char *name) __asm__("FUN_086f5220");
    int removeDir(const char *name) __asm__("FUN_086f59f8");
    bool write(const void *data, int size) __asm__("FUN_086f5080");
    bool Delete() __asm__("FUN_086f5bfc");

    char m_name[250];
    int m_fd;
    void *m_pipe;
};

bool CFileIO::write(const void *data, int size)
{
    bool ok = false;
    CHBTrace trace(&s_writeTrace);
    if (data) {
        int count;
        if (m_fd >= 0)
            count = ::write(m_fd, data, size);
        else if (m_pipe)
            count = fwrite(data, 1, size, m_pipe);
        else
            return false;
        if (count != size)
            trace.info(s_writeError, count, size);
        else
            ok = true;
    }
    return ok;
}

bool CFileIO::Delete()
{
    bool ok = false;
    CHBTrace trace(&s_deleteTrace);
    int directory = isDirectory(m_name);
    if (directory >= 0) {
        if (directory == 0) {
            chmod(m_name, 128);
            if (unlink(m_name) == 0)
                ok = true;
            else
                trace.error(s_deleteError, m_name, errorText(*errorNumber()));
        } else {
            ok = removeDir(m_name) == 0;
        }
    }
    return ok;
}
