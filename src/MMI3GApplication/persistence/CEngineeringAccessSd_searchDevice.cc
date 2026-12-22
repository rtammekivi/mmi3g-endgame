/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiSdSearchDevice __asm__("d_09d04348");
extern const char sFirstSlot[] __asm__("s_096d0e44");
extern const char sSecondSlot[] __asm__("s_096d0e4c");
extern const char sUnknownSlot[] __asm__("s_096d0ee8");

bool CEngineeringAccessSd::searchDevice(const CMlDeviceList &devices, int slot)
{
    CHBTrace trace(&tiSdSearchDevice);
    CHBString name;
    switch (slot) {
    case 1:
        name = sFirstSlot;
        break;
    case 2:
        name = sSecondSlot;
        break;
    default:
        trace.error(sUnknownSlot);
        return false;
    }
    for (int i = 0; i < devices.size(); i++) {
        if (devices.at(i).m_name.find(name) != devices.at(i).m_name.end())
            return true;
    }
    return false;
}
