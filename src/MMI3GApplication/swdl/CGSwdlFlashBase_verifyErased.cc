/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlFlashDeviceC1Ev=0x086edb54 _ZN16CSwdlFlashDeviceD1Ev=0x086edb7c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_verifyTrace __asm__("d_09ce57cc");
extern const char s_openFailed[] __asm__("s_095cd61c");
extern const char s_sectorFailed[] __asm__("s_095cd670");
extern const char s_seekFailed[] __asm__("s_095cd6c4");
extern const char s_allocFailed[] __asm__("s_095cd6fc");
extern const char s_readFailed[] __asm__("s_095cd734");
extern const char s_notEmpty[] __asm__("s_095cd774");
extern const char s_notEmptyError[] __asm__("s_095cd7bc");
extern const char s_closeFailed[] __asm__("s_095cd7dc");

class CSwdlFlashDevice {
public:
    CSwdlFlashDevice();
    ~CSwdlFlashDevice();
    int m_0[2];
};

class CGSwdlFlashBase {
public:
    int verifyErased(unsigned address, unsigned sector) __asm__("FUN_086de948");
    int open(CSwdlFlashDevice &device, const CHBString &name, int mode, int isRaw) __asm__("FUN_086de224");
    int seek(CSwdlFlashDevice &device, unsigned address, int isRelative) __asm__("FUN_086de3cc");
    int read(CSwdlFlashDevice &device, unsigned size, char *data, int *count) __asm__("FUN_086de348");
    int close(CSwdlFlashDevice &device) __asm__("FUN_086de29c");
    unsigned sectorSize() __asm__("FUN_086de1e4");
    CHBString m_name;
};

int CGSwdlFlashBase::verifyErased(unsigned address, unsigned sector)
{
    CHBTrace trace(&s_verifyTrace);
    CSwdlFlashDevice device;
    if (!open(device, m_name, 3, 1)) {
        trace.info(s_openFailed, m_name.c_str());
        return 0;
    }
    if (!seek(device, sector, 0)) {
        trace.info(s_sectorFailed, sector);
        close(device);
        return 0;
    }
    if (!seek(device, 0, 1)) {
        trace.info(s_seekFailed);
        close(device);
        return 0;
    }
    char *data = new char[sectorSize()];
    if (!data) {
        trace.info(s_allocFailed);
        close(device);
        return 0;
    }
    int count = 0;
    if (!read(device, sectorSize(), data, &count)) {
        trace.info(s_readFailed, data);
        close(device);
        delete[] data;
        return 0;
    }
    for (unsigned i = 0; i < sectorSize(); i++) {
        if (data[i] != -1) {
            trace.info(s_notEmpty, address + i);
            trace.error(s_notEmptyError, address + i);
            close(device);
            delete[] data;
            return 0;
        }
    }
    delete[] data;
    if (!close(device)) {
        trace.info(s_closeFailed);
        return 0;
    }
    return 1;
}
