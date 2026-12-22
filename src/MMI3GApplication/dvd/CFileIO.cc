/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CFileIOHolderD1Ev=0x085e1bc0 _ZdlPv=0x0807e414 */
#include "CDiagDVDTestExecuteJob.h"

enum { INVALID_FILE = -1, ERROR_NOT_OPEN = 1024 };

extern "C" int *__get_errno_ptr() __asm__("FUN_0804acc0");
extern "C" int openFile(const char *name, int flags, ...) __asm__("FUN_0804b9a8");
extern "C" int closeFile(int file) __asm__("FUN_0804d12c");
extern "C" unsigned atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");

extern const CHBTraceInfo traceOpen __asm__("d_09ce1de0");
extern const CHBTraceInfo traceClose __asm__("d_09ce1dd4");
extern const char sClosed[] __asm__("s_09593930");
extern const char sOpened[] __asm__("s_09593950");

void CFileIO::close()
{
    CHBTrace trace(&traceClose);
    int file = m_file;
    if (file == INVALID_FILE)
        *__get_errno_ptr() = ERROR_NOT_OPEN;
    else
        closeFile(file);
    trace.info(sClosed, *__get_errno_ptr());
}

bool CFileIO::open(const CHBString &name, int flags)
{
    CHBTrace trace(&traceOpen);
    int file = openFile(name.c_str(), flags);
    m_file = file;
    bool opened = true;
    if (file == INVALID_FILE)
        opened = false;
    trace.info(sOpened, m_file);
    return opened;
}

inline int CFileIOHolder::decrement()
{
    return atomic_sub_value(&m_references, 1) != 1;
}

void CFileIOHolder::release()
{
    if (!decrement()) {
        m_file->close();
        delete this;
    }
}
