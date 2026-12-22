/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlFlashDeviceC1Ev=0x086edb54 _ZN16CSwdlFlashDeviceD1Ev=0x086edb7c printf=0x08048fc4 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_eraseTrace __asm__("d_09ce57e4");
extern const char s_open[] __asm__("s_095cd4e0");
extern const char s_openFailed[] __asm__("s_095cd1a8");
extern const char s_device[] __asm__("s_095cd4ec");
extern const char s_controlled[] __asm__("s_095cd4fc");
extern const char s_infoFailed[] __asm__("s_095cd510");
extern const char s_noUnit[] __asm__("s_095cd52c");
extern const char s_eraseFailed[] __asm__("s_095cd544");
extern const char s_unitSize[] __asm__("s_095cd560");
extern const char s_erasing[] __asm__("s_095cd578");
extern const char s_calling[] __asm__("s_095cd5a0");
extern const char s_status[] __asm__("s_095cd5c4");
extern const char s_offset[] __asm__("s_095cd5d4");
extern const char s_limit[] __asm__("s_095cd5e8");
extern const char s_called[] __asm__("s_095cd5f8");

extern "C" int printf(const char *format, ...);
int *errnoAddress() __asm__("FUN_0804acc0");
int sendControl(int fd, unsigned code, void *data, unsigned size, int *info) __asm__("FUN_086e8bdc");

class CSwdlFlashDevice {
public:
    CSwdlFlashDevice();
    ~CSwdlFlashDevice();
    int fd() const __asm__("FUN_086edbae");
    int m_0[2];
};

struct CSwdlArrayInfo {
    int m_0[2];
    unsigned m_unitSize;
    int m_c;
};

struct CSwdlEraseRequest {
    int m_status;
    unsigned m_offset;
    unsigned m_limit;
};

class CGSwdlFlashBase {
public:
    int erase(unsigned address) __asm__("FUN_086de6e0");
    int open(CSwdlFlashDevice &device, const CHBString &name, int mode, int isRaw) __asm__("FUN_086de224");
    int close(CSwdlFlashDevice &device) __asm__("FUN_086de29c");
    unsigned sectorSize() __asm__("FUN_086de1e4");
    CHBString m_name;
};

int CGSwdlFlashBase::erase(unsigned address)
{
    CHBTrace trace(&s_eraseTrace);
    CSwdlArrayInfo info;
    CSwdlEraseRequest request;
    CSwdlFlashDevice device;
    trace.info(s_open, m_name.c_str());
    if (!open(device, m_name, 3, 1)) {
        trace.error(s_openFailed, m_name.c_str());
        return 0;
    }
    printf(s_device, device.fd());
    int status = sendControl(device.fd(), 0xc0100903, &info, sizeof(info), 0);
    printf(s_controlled, status);
    if (status) {
        *errnoAddress() = status;
        trace.error(s_infoFailed);
        return 0;
    }
    if (!info.m_unitSize) {
        trace.error(s_noUnit);
        return 0;
    }
    printf(s_unitSize, info.m_unitSize);
    unsigned unit = info.m_unitSize;
    unsigned start = address / unit * unit;
    unsigned end = address + sectorSize();
    unsigned last = (end + unit - 1) / unit * unit;
    do {
        trace.info(s_erasing, start, end - 1, last - 1);
    } while (0);
    request.m_status = 0;
    request.m_limit = unit;
    request.m_offset = start;
    while (request.m_offset < end) {
        printf(s_calling);
        printf(s_status, request.m_status);
        printf(s_offset, request.m_offset);
        printf(s_limit, request.m_limit);
        status = sendControl(device.fd(), 0x800c0900, &request, sizeof(request), 0);
        do {
            printf(s_called, device.fd(), 0x800c0900, sizeof(request), status);
        } while (0);
        if (status) {
            *errnoAddress() = status;
            trace.info(s_eraseFailed);
            return 0;
        }
        request.m_offset += unit;
    }
    close(device);
    return 1;
}
