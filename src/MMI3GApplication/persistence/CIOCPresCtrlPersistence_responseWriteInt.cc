/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo tiResponseWriteInt __asm__("d_09d03a18");
extern const char sSourceFile[] __asm__("s_096c303c");
extern const char sForId[] __asm__("s_096c4ce4");
extern const char sUnknownId[] __asm__("s_096c4cf0");

void CIOCPresCtrlPersistence::processResponseWriteInt(const unsigned char *data)
{
    CHBTrace trace(&tiResponseWriteInt);
    if (!data)
        hbAssertFailed(5123, sSourceFile);
    switch (data[0]) {
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 34:
    case 38:
    case 41:
        m_stub->responseWriteInt(3, persistenceKey(data[0]), 0);
        if (trace.isEnabled(64))
            trace.debug(sForId, persistenceKey(data[0]));
        break;
    default:
        trace.warning(sUnknownId, data[0]);
        break;
    }
    finishResponse();
}
