/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo tiResponseDeviceList __asm__("d_09d03a90");
extern const char sSourceFile[] __asm__("s_096c303c");
extern const char sIndex[] __asm__("s_096c4cc4");
extern const char sResponseValue[] __asm__("s_096c4ccc");

void CIOCPresCtrlPersistence::processResponseDeviceList(const unsigned char *data)
{
    CHBTrace trace(&tiResponseDeviceList);
    if (!data)
        hbAssertFailed(5954, sSourceFile);
    unsigned bit = 1;
    unsigned mask = data[0] | data[1] << 8 | data[2] << 16 | data[3] << 24;
    m_deviceListMask[BUILD_IN] = mask & 0x89ffffff;
    for (unsigned char i = 0; i <= 31; i++) {
        if (trace.isEnabled(8))
            trace.info(sIndex, i);
        if (bit & m_deviceListMask[REQUESTED]) {
            int value = 0;
            if (mask & bit)
                value = 1;
            if (trace.isEnabled(8))
                trace.info(sResponseValue, value);
            m_stub->responseReadInt(3, 0x100010u + i, value, 0);
        }
        bit <<= 1;
    }
    m_deviceListMask[REQUESTED] = 0;
    finishResponse();
}
