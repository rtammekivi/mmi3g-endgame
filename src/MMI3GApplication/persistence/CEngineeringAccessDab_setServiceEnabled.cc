/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

int CEngineeringAccessDab::setServiceEnabled(int key, int on)
{
    if (m_service != -1 && m_tuner) {
        unsigned short mask;
        switch (key) {
        case 0x110058:
            mask = 0x1;
            break;
        case 0x110059:
            mask = 0x2;
            break;
        case 0x11005a:
            mask = 0x4;
            break;
        case 0x11005b:
            mask = 0x80;
            break;
        case 0x11005c:
            mask = 0x100;
            break;
        case 0x11005d:
            mask = 0x200;
            break;
        case 0x11005e:
            mask = 0x400;
            break;
        case 0x11005f:
            mask = 0x800;
            break;
        case 0x110060:
            mask = 0x1000;
            break;
        default:
            return 0;
        }
        if (on)
            m_serviceMask |= mask;
        else
            m_serviceMask &= ~mask;
        m_tuner->setServiceMask(m_serviceMask);
        return 1;
    }
    return 0;
}
