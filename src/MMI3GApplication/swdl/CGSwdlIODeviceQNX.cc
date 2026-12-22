/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSwdlIODeviceQNX.h"
#include "CHBSWDLDebugLog.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceOpen __asm__("d_09d77abc");
extern const char modeNoAccess[] __asm__("s_0994a098");
extern const char modeRead[] __asm__("s_0994a0a4");
extern const char modeWrite[] __asm__("s_0994a0ac");
extern const char modeReadWrite[] __asm__("s_0994a0b4");
extern const char modeUnknown[] __asm__("s_0994a0c0");
extern const char msgOpen[] __asm__("s_0994a0c4");
extern const char textEOK[] __asm__("s_0994a0f4");
extern const char textEPERM[] __asm__("s_0994a104");
extern const char textENOENT[] __asm__("s_0994a11c");
extern const char textESRCH[] __asm__("s_0994a140");
extern const char textEINTR[] __asm__("s_0994a158");
extern const char textEIO[] __asm__("s_0994a178");
extern const char textENXIO[] __asm__("s_0994a188");
extern const char textEBADF[] __asm__("s_0994a1ac");
extern const char textEAGAIN[] __asm__("s_0994a1c4");
extern const char textENOMEM[] __asm__("s_0994a1e4");
extern const char textEACCES[] __asm__("s_0994a200");
extern const char textEFAULT[] __asm__("s_0994a21c");
extern const char textENOTBLK[] __asm__("s_0994a234");
extern const char textEBUSY[] __asm__("s_0994a254");
extern const char textENODEV[] __asm__("s_0994a274");
extern const char textEXDEV[] __asm__("s_0994a28c");
extern const char textUnknown[] __asm__("s_0994a2a8");
extern const char msgFailed[] __asm__("s_0994a2ac");

unsigned lastSystemError() __asm__("FUN_08081b5c");

enum {
    EOK = 0,
    EPERM = 1,
    ENOENT = 2,
    ESRCH = 3,
    EINTR = 4,
    EIO = 5,
    ENXIO = 6,
    EBADF = 9,
    EAGAIN = 11,
    ENOMEM = 12,
    EACCES = 13,
    EFAULT = 14,
    ENOTBLK = 15,
    EBUSY = 16,
    ENODEV = 19,
    EXDEV = 18
};

enum {
    ControlCodeStart = 0xc0040517,
    ControlCodeFinish = 0xc0040518,
    ControlCodeVersions = 0xc0040503
};

int CGSwdlIODeviceQNX::open(int mode)
{
    CHBTrace trace(&traceOpen);
    int result = 0;
    CHBString modeName;
    if (m_name.length()) {
        switch (mode) {
        case NoAccess:
            modeName = modeNoAccess;
            break;
        case Read:
            modeName = modeRead;
            break;
        case Write:
            modeName = modeWrite;
            break;
        case ReadWrite:
            modeName = modeReadWrite;
            break;
        default:
            modeName = modeUnknown;
            break;
        }
        trace.info(msgOpen, mode, modeName.c_str(), m_name.c_str());
        swdlDebugLog(msgOpen, mode, modeName.c_str(), m_name.c_str());
        result = m_device.open(m_name.c_str(), mode);
        if (result != 1) {
            unsigned error = lastSystemError();
            CHBString text;
            switch (error) {
            case EOK:
                text = textEOK;
                break;
            case EPERM:
                text = textEPERM;
                break;
            case ENOENT:
                text = textENOENT;
                break;
            case ESRCH:
                text = textESRCH;
                break;
            case EINTR:
                text = textEINTR;
                break;
            case EIO:
                text = textEIO;
                break;
            case ENXIO:
                text = textENXIO;
                break;
            case EBADF:
                text = textEBADF;
                break;
            case EAGAIN:
                text = textEAGAIN;
                break;
            case ENOMEM:
                text = textENOMEM;
                break;
            case EACCES:
                text = textEACCES;
                break;
            case EFAULT:
                text = textEFAULT;
                break;
            case ENOTBLK:
                text = textENOTBLK;
                break;
            case EBUSY:
                text = textEBUSY;
                break;
            case ENODEV:
                text = textENODEV;
                break;
            case EXDEV:
                text = textEXDEV;
                break;
            default:
                text = textUnknown;
                break;
            }
            trace.info(msgFailed, error, error, text.c_str());
            swdlDebugLog(msgFailed, error, error, text.c_str());
        }
    }
    return result;
}

int CGSwdlIODeviceQNX::controlCode(int control)
{
    int code = 0;
    switch (control) {
    case ControlFinish:
        code = ControlCodeFinish;
        break;
    case ControlStart:
        code = ControlCodeStart;
        break;
    case ControlVersions:
        code = ControlCodeVersions;
        break;
    }
    return code;
}
