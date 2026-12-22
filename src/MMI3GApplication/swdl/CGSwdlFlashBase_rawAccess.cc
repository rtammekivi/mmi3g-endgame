/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CSwdlFlashFileC1Ev=0x086edb54 _ZN14CSwdlFlashFileD1Ev=0x086edb7c */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_writeTrace __asm__("d_09ce5814");
extern const CHBTraceInfo s_readTrace __asm__("d_09ce5820");
extern const char s_writeOpened[] __asm__("s_095cd208");
extern const char s_written[] __asm__("s_095cd23c");
extern const char s_writeLength[] __asm__("s_095cd274");
extern const char s_writeSeek[] __asm__("s_095cd2b4");
extern const char s_writeSeekLocation[] __asm__("s_095cd2e0");
extern const char s_writeCloseFailed[] __asm__("s_095cd320");
extern const char s_writeClosed[] __asm__("s_095cd360");
extern const char s_writeOpenFailed[] __asm__("s_095cd3a0");
extern const char s_readMountPoint[] __asm__("s_095cd3e0");
extern const char s_readSeek[] __asm__("s_095cd418");
extern const char s_readLength[] __asm__("s_095cd458");
extern const char s_readCloseFailed[] __asm__("s_095cd4a0");
extern const char s_flashBase[] __asm__("s_095cd1f4");

class CSwdlFlashFile {
public:
    CSwdlFlashFile();
    ~CSwdlFlashFile();
    int m_0[2];
};

class CGSwdlFlashBase {
public:
    int flashRawRead(unsigned address, unsigned size, void *data) __asm__("FUN_086de588");
    int flashRawWrite(unsigned address, unsigned size, const void *data) __asm__("FUN_086de424");
    int open(CSwdlFlashFile &file, const CHBString &name, int mode, int isRaw) __asm__("FUN_086de224");
    int seek(CSwdlFlashFile &file, unsigned position, int isRelative) __asm__("FUN_086de3cc");
    int write(CSwdlFlashFile &file, unsigned size, const void *data, unsigned *written) __asm__("FUN_086de2e4");
    int read(CSwdlFlashFile &file, unsigned size, void *data, unsigned *count) __asm__("FUN_086de348");
    int close(CSwdlFlashFile &file) __asm__("FUN_086de29c");
    CHBString m_mountPoint;
};

int CGSwdlFlashBase::flashRawWrite(unsigned address, unsigned size, const void *data)
{
    int result = 1;
    CHBTrace trace(&s_writeTrace);
    CSwdlFlashFile file;
    if (open(file, m_mountPoint, 3, 1) == 1) {
        trace.info(s_writeOpened, m_mountPoint.c_str());
        if (seek(file, address, 0) == 1) {
            if (seek(file, 0, 1) == 1) {
                unsigned written = 0;
                if (write(file, size, data, &written) == 1) {
                    trace.info(s_written, written);
                    result = 0;
                } else {
                    trace.error(s_writeLength, written, size);
                }
            } else {
                trace.error(s_writeSeek);
            }
        } else {
            trace.error(s_writeSeekLocation, address);
        }
        if (!close(file)) {
            trace.error(s_writeCloseFailed, m_mountPoint.c_str());
            result = 1;
        } else {
            trace.info(s_writeClosed, m_mountPoint.c_str());
        }
    } else {
        trace.error(s_writeOpenFailed, m_mountPoint.c_str());
    }
    return result;
}

int CGSwdlFlashBase::flashRawRead(unsigned address, unsigned size, void *data)
{
    CHBTrace trace(&s_readTrace);
    CSwdlFlashFile file;
    if (!open(file, m_mountPoint, 0, 1)) {
        trace.info(s_readMountPoint, m_mountPoint.c_str());
        return 1;
    }
    if (!seek(file, address, 0)) {
        trace.info(s_readSeek, address);
        close(file);
        return 1;
    }
    unsigned count = 0;
    if (!read(file, size, data, &count)) {
        trace.info(s_readLength, count, size);
        close(file);
        return 1;
    }
    if (close(file) != 1) {
        hbAssertFailed(293, s_flashBase);
        trace.info(s_readCloseFailed, m_mountPoint.c_str());
    }
    return 0;
}
