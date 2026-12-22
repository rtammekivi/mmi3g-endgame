/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

extern const char *unknownKeyText __asm__("d_09a50340");
extern const CHBTraceInfo tiTunerWriteInt __asm__("d_09d04210");
extern const char sWriteInt[] __asm__("s_096ce09c");

void CEngineeringAccessTunerAnnouncement::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&tiTunerWriteInt);
    unsigned short status = 0xffff;
    m_result = 0;
    if (m_tuner) {
        switch (key) {
        case 0x1f0002:
            status = value == 0 ? 0 : 0x1fff;
            break;
        case 0x1f0003:
            if (value == 0)
                status = m_mask &= 0xfffe;
            else
                status = m_mask |= 0x1;
            break;
        case 0x1f0004:
            if (value == 0)
                status = m_mask &= 0xfffd;
            else
                status = m_mask |= 0x2;
            break;
        case 0x1f0005:
            if (value == 0)
                status = m_mask &= 0xfffb;
            else
                status = m_mask |= 0x4;
            break;
        case 0x1f0006:
            if (value == 0)
                status = m_mask &= 0xfff7;
            else
                status = m_mask |= 0x8;
            break;
        case 0x1f0007:
            if (value == 0)
                status = m_mask &= 0xffef;
            else
                status = m_mask |= 0x10;
            break;
        case 0x1f0008:
            if (value == 0)
                status = m_mask &= 0xffdf;
            else
                status = m_mask |= 0x20;
            break;
        case 0x1f0009:
            if (value == 0)
                status = m_mask &= 0xffbf;
            else
                status = m_mask |= 0x40;
            break;
        case 0x1f000a:
            if (value == 0)
                status = m_mask &= 0xff7f;
            else
                status = m_mask |= 0x80;
            break;
        case 0x1f000b:
            if (value == 0)
                status = m_mask &= 0xfeff;
            else
                status = m_mask |= 0x100;
            break;
        case 0x1f000c:
            if (value == 0)
                status = m_mask &= 0xfdff;
            else
                status = m_mask |= 0x200;
            break;
        case 0x1f000d:
            if (value == 0)
                status = m_mask &= 0xfbff;
            else
                status = m_mask |= 0x400;
            break;
        case 0x1f000e:
            if (value == 0)
                status = m_mask &= 0xf7ff;
            else
                status = m_mask |= 0x800;
            break;
        case 0x1f000f:
            if (value == 0)
                status = m_mask &= 0xefff;
            else
                status = m_mask |= 0x1000;
            break;
        case 0x1f0014:
            if (value == 0)
                status = m_mask |= 0x1;
            else
                status = m_mask &= 0xfffe;
            break;
        default:
            trace.warning(sWriteInt, unknownKeyText);
            m_result = 2;
            break;
        }
    } else {
        m_result = 6;
    }
    if (m_result != 0)
        m_stub->responseWriteInt(1, key, m_result);
    else if (status != 0xffff)
        m_tuner->setMask(status);
}
