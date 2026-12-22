/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50340");
extern const CHBTraceInfo tiTunerReadInt __asm__("d_09d04204");
extern const char sReadInt[] __asm__("s_096ce0dc");

void CEngineeringAccessTunerAnnouncement::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiTunerReadInt);
    int value = 0;
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x1f0002:
            value = m_mask >= 0x1fff;
            break;
        case 0x1f0003:
            value = (m_mask & 0x1) > 0;
            break;
        case 0x1f0004:
            value = (m_mask & 0x2) > 0;
            break;
        case 0x1f0005:
            value = (m_mask & 0x4) > 0;
            break;
        case 0x1f0006:
            value = (m_mask & 0x8) > 0;
            break;
        case 0x1f0007:
            value = (m_mask & 0x10) > 0;
            break;
        case 0x1f0008:
            value = (m_mask & 0x20) > 0;
            break;
        case 0x1f0009:
            value = (m_mask & 0x40) > 0;
            break;
        case 0x1f000a:
            value = (m_mask & 0x80) > 0;
            break;
        case 0x1f000b:
            value = (m_mask & 0x100) > 0;
            break;
        case 0x1f000c:
            value = (m_mask & 0x200) > 0;
            break;
        case 0x1f000d:
            value = (m_mask & 0x400) > 0;
            break;
        case 0x1f000e:
            value = (m_mask & 0x800) > 0;
            break;
        case 0x1f000f:
            value = (m_mask & 0x1000) > 0;
            break;
        case 0x1f0014:
            value = (m_mask & 0x1) <= 0;
            break;
        default:
            trace.warning(sReadInt, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    m_stub->responseReadInt(1, key, value, m_result);
}
