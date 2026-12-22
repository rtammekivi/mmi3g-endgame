/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN11CHBByteListC2Ev=0x08085636 _ZN17CBluetoothAddressC1Ev=0x089d605c _ZN17CBluetoothAddressC1ERKS_=0x089d6094 _ZN17CBluetoothAddressC1ERK12CMostPayload=0x089d6348 _ZN17CBluetoothAddressD1Ev=0x089d6044 _ZN21CBluetoothDeviceClassC1Ev=0x089d5f1c _ZN20CtemicMostDeviceInfoC2Ev=0x089ed5b0 _ZN20CtemicMostDeviceInfoC2EPK12CMostMessage=0x089ed68c _ZTV25CtemicbluetoothDeviceInfo=0x09722e64 _ZN25CtemicbluetoothDeviceInfoC1Ev=0x089d5c40 _ZN25CtemicbluetoothDeviceInfoC1EPK12CMostMessage=0x089d5bdc _Znwj=0x0807e738 _ZN12CMostPayloadC1Ei=0x0807dc60 */
#include "CTemicBTConnectionList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileName[] __asm__("s_09722f0c");
extern const char invalidIndex[] __asm__("s_09722f28");

CTemicBTConnectionListEntry &CTemicBTConnectionList::at(int index)
{
    CHBTrace trace(&connectionListTrace);
    if (index >= 0 && index < m_entries.count())
        return m_entries[index];
    trace.error(invalidIndex, index, m_entries.count());
    hbAssertFailed(167, fileName);
    return m_invalid;
}

int CTemicBTConnectionList::find(const CTemicBTConnectionListEntry &entry) const
{
    CHBTrace trace(&connectionListTrace);
    for (int i = 0; i < m_entries.count(); i++) {
        if (m_entries[i].m_address == entry.m_address && m_entries[i].m_instance == entry.m_instance)
            return i;
    }
    return -1;
}
