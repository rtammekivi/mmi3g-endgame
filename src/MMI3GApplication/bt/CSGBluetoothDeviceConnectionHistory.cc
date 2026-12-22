/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CSGBluetoothApi.h"

class CBTDevice {
public:
    CHBString getAddress() const __asm__("FUN_08f6e854");

private:
    int m_0[5];
};

extern const CHBTraceInfo traceDevice __asm__("d_09cdc998");
extern const char msgRemoveHistoryEntry[] __asm__("s_0951ea48");

CHBString nameOf(const unsigned short &id) __asm__("FUN_08486038");

class CSGBluetoothDevice {
public:
    void requestRemoveConnectionHistoryEntry(const CBTDevice &device, const unsigned short &uuid)
        __asm__("FUN_0847ff28");

private:
    int m_0[5];
    CSGBluetoothApi m_api;
};

void CSGBluetoothDevice::requestRemoveConnectionHistoryEntry(const CBTDevice &device, const unsigned short &uuid)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRemoveHistoryEntry);
    m_api.Call_BSS_GAP_ConnectionHistoryEntryRemove(device.getAddress(), nameOf(uuid), 0);
}
