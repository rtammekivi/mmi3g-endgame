/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiDvdProcessEvent __asm__("d_09d04444");
extern const char sDriveError[] __asm__("s_096d2d2c");
extern const char sNoErrors[] __asm__("s_096d2d50");
extern const char sLoaderError[] __asm__("s_096d2d68");

void CEngineeringAccessDvd::processEvent(const SEngineeringEvent &event)
{
    switch (event.m_code) {
    case 1:
        if ((m_flags & 1) && m_drive->driveError()) {
            CHBTrace trace(&tiDvdProcessEvent);
            trace.info(sDriveError);
            m_stub->responseReadInt(1, 0x160018, -1, 4);
            m_flags &= ~1;
        }
        break;
    case 0xc0000000: {
        int value = 0;
        if (m_flags & 1) {
            CHBTrace trace(&tiDvdProcessEvent);
            m_flags &= ~1;
            if (m_drive->loaderState() == 8) {
                trace.info(sNoErrors);
                m_result = 0;
            } else {
                trace.info(sLoaderError);
                value = -1;
                m_result = 4;
            }
            m_stub->responseReadInt(1, 0x160018, value, m_result);
        }
        break;
    }
    }
}
