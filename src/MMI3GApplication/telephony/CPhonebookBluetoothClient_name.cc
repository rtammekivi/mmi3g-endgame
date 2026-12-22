/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9THBVectorI24CPhonebookBluetoothEntryEixEi=0x087f87b4 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07638 __asm__("d_09d07638");
extern const char s_0970aa74[] __asm__("s_0970aa74");
extern const char s_0970aa78[] __asm__("s_0970aa78");
extern const char s_0970aaa0[] __asm__("s_0970aaa0");

CHBString CPhonebookBluetoothClient::getName(CHBString address)
{
    CHBString name(s_0970aa74);
    CHBTrace trace(&d_09d07638);
    for (int i = 0; i < m_devices.count() && name == CHBString(s_0970aa74); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_0970aa78, m_devices[i].m_address.c_str(), address.c_str(), i, m_devices.count());
        if (m_devices[i].m_address == address)
            name = m_devices[i].m_name;
    }
    if (trace.isEnabled(64))
        trace.debug(s_0970aaa0, address.c_str(), name.c_str());
    return name;
}
