/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

int CEngineeringAccessDab::serviceEnabled(int key)
{
    if (m_service != -1 && m_tuner) {
        m_request.m_value = m_tuner->m_maskStatus;
        unsigned short mask = m_tuner->mask();
        int enabled;
        switch (key) {
        case 0x110058:
            enabled = mask & 0x1;
            break;
        case 0x110059:
            enabled = mask & 0x2;
            break;
        case 0x11005a:
            enabled = mask & 0x4;
            break;
        case 0x11005b:
            enabled = mask & 0x80;
            break;
        case 0x11005c:
            enabled = mask & 0x100;
            break;
        case 0x11005d:
            enabled = mask & 0x200;
            break;
        case 0x11005e:
            enabled = mask & 0x400;
            break;
        case 0x11005f:
            enabled = mask & 0x800;
            break;
        case 0x110060:
            enabled = mask & 0x1000;
            break;
        default:
            enabled = 0;
            break;
        }
        if (enabled)
            return 1;
    }
    return 0;
}
