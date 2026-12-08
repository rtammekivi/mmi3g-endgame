/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CBTDeviceC1ERK9CHBString=0x08f6e968 _ZN9CBTDeviceD1Ev=0x08f6e730 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CBluetoothPresCtrl.h"
#include "CSGBluetoothApi.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileSGBluetoothDevice[] __asm__("s_0951e7c0");
extern const CHBTraceInfo traceDevice __asm__("d_09cdc998");
extern const char msgSendHCICommand[] __asm__("s_0951eb60");
extern const char msgGetServiceList[] __asm__("s_0951e91c");
extern const char msgHciFatalError[] __asm__("s_0951ebfc");
extern const char msgHciFatalErrorState[] __asm__("s_0951ec3c");
extern const char msgRespSendHCICommand[] __asm__("s_0951eba0");
extern const char msgDisconnected[] __asm__("s_0951ec74");
extern const char msgDisconnectedFailed[] __asm__("s_0951ecd0");
extern const char msgPairingError[] __asm__("s_0951ed0c");
extern const char msgPairingErrorFailed[] __asm__("s_0951ed64");
extern const char msgEnableBluetooth[] __asm__("s_0951e804");
extern const char msgDisableBluetooth[] __asm__("s_0951e874");
extern const char msgStoreDatabase[] __asm__("s_0951e958");
extern const char msgDeleteDatabase[] __asm__("s_0951e9d0");
extern const char msgRespOpen[] __asm__("s_0951e834");
extern const char msgRespClose[] __asm__("s_0951e8a4");
extern const char msgRespDatabaseStore[] __asm__("s_0951e984");
extern const char msgRespDatabaseDelete[] __asm__("s_0951e9fc");
extern const char msgRespConnectionHistoryEntryRemove[] __asm__("s_0951ea84");
extern const char msgRespEnabledServicesSet[] __asm__("s_0951eadc");

class CSGBluetoothCallbacks {
public:
    virtual ~CSGBluetoothCallbacks();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void onOpen(const int &result);
    virtual void onClose(const int &result);
    virtual void f16();
    virtual void f17();
    virtual void onStoreDatabase(const int &result);
    virtual void onDeleteDatabase(const int &result);
    virtual void onHciFatalError();
    virtual void onDisconnected(const CBTDevice &device, const int &reason);
    virtual void onRemoveConnectionHistoryEntry(const int &result);
    virtual void onSetEnabledServices(const int &result);
    virtual void f24();
    virtual void onSendHCICommand(const CHBString &command, const int &result);
    virtual void onPairingError(const CBTDevice &device, const int &reason);
    virtual void onPairingComplete(const CBTDevice &device);
};

class CSGBluetoothDevice {
public:
    void requestEnableBluetooth() __asm__("FUN_0847fa84");
    void requestDisableBluetooth() __asm__("FUN_0847fb5c");
    void requestStoreDatabase() __asm__("FUN_0847fd70");
    void requestSendHCICommand(const CHBString &command) __asm__("FUN_0848015c");
    void requestGetServiceList(const CBTDevice &device) __asm__("FUN_0847fcb4");
    void Evnt_BssGapHciFatalError(int error) __asm__("FUN_08480250");
    void Resp_BSS_GAP_SendHCICommand(const CHBString &command, const int &result, int status) __asm__("FUN_084801c4");
    void Evnt_BssGapDeviceDisconnected(const CHBString &address, const int &reason, int status) __asm__("FUN_084802d0");
    void Evnt_BssGapPairingError(const CHBString &address, const int &reason, int status) __asm__("FUN_08480384");
    void requestDeleteDatabase() __asm__("FUN_0847fe4c");
    void Resp_BSS_GAP_Open(const int &a, int b) __asm__("FUN_0847fae0");
    void Resp_BSS_GAP_Close(const int &a, int b) __asm__("FUN_0847fbb8");
    void Resp_BSS_GAP_DatabaseStore(const int &a, int b) __asm__("FUN_0847fdcc");
    void Resp_BSS_GAP_DatabaseDelete(const int &a, int b) __asm__("FUN_0847fea8");
    void Resp_BSS_GAP_ConnectionHistoryEntryRemove(const int &a, int b) __asm__("FUN_0847ffc8");
    void Resp_BSS_GAP_EnabledServicesSet(const int &a, int b) __asm__("FUN_0848005c");

private:
    CSGBluetoothCallbacks *callbacks() { return &m_cb; }

    int m_0[5];
    CSGBluetoothApi m_api;
    char m_21[0xb0 - 21];
    CSGBluetoothCallbacks m_cb;
};

void CSGBluetoothDevice::requestEnableBluetooth()
{
    CHBTrace trace(&traceDevice);
    trace.info(msgEnableBluetooth);
    m_api.Call_BSS_GAP_Open(0);
}

void CSGBluetoothDevice::requestDisableBluetooth()
{
    CHBTrace trace(&traceDevice);
    trace.info(msgDisableBluetooth);
    m_api.Call_BSS_GAP_Close(0);
}

void CSGBluetoothDevice::requestStoreDatabase()
{
    CHBTrace trace(&traceDevice);
    trace.info(msgStoreDatabase);
    m_api.Call_BSS_GAP_DatabaseStore(0);
}

void CSGBluetoothDevice::requestDeleteDatabase()
{
    CHBTrace trace(&traceDevice);
    trace.info(msgDeleteDatabase);
    m_api.Call_BSS_GAP_DatabaseDelete(0);
}

void copyArrayCSGBluetoothDevice(int *dst, const int *src, int n) __asm__("FUN_08480dc0");

void copyArrayCSGBluetoothDevice(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSGBluetoothDevice);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void CSGBluetoothDevice::Resp_BSS_GAP_Open(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespOpen, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onOpen(b == 0 ? a : 4);
}

void CSGBluetoothDevice::Resp_BSS_GAP_Close(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespClose, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onClose(b == 0 ? a : 4);
}

void CSGBluetoothDevice::Resp_BSS_GAP_DatabaseStore(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespDatabaseStore, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onStoreDatabase(b == 0 ? a : 4);
}

void CSGBluetoothDevice::Resp_BSS_GAP_DatabaseDelete(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespDatabaseDelete, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onDeleteDatabase(b == 0 ? a : 4);
}

void CSGBluetoothDevice::Resp_BSS_GAP_ConnectionHistoryEntryRemove(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespConnectionHistoryEntryRemove, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onRemoveConnectionHistoryEntry(b == 0 ? a : 4);
}

void CSGBluetoothDevice::Resp_BSS_GAP_EnabledServicesSet(const int &a, int b)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespEnabledServicesSet, b, a);
    CSGBluetoothCallbacks *cb = callbacks();
    cb->onSetEnabledServices(b == 0 ? a : 4);
}

void CSGBluetoothDevice::requestSendHCICommand(const CHBString &command)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgSendHCICommand, command.c_str());
    m_api.Call_BSS_GAP_SendHCICommand(command, 0);
}

void CSGBluetoothDevice::requestGetServiceList(const CBTDevice &device)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgGetServiceList, device.getAddress().c_str());
    m_api.Call_BSS_GAP_ServiceListGet(device.getAddress(), 0);
}

void CSGBluetoothDevice::Evnt_BssGapHciFatalError(int error)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgHciFatalError, error);
    if (error == 0)
        callbacks()->onHciFatalError();
    else
        trace.error(msgHciFatalErrorState);
}

void CSGBluetoothDevice::Resp_BSS_GAP_SendHCICommand(const CHBString &command, const int &result, int status)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgRespSendHCICommand, status, command.c_str(), result);
    callbacks()->onSendHCICommand(command, status == 0 ? result : 4);
}

void CSGBluetoothDevice::Evnt_BssGapDeviceDisconnected(const CHBString &address, const int &reason, int status)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgDisconnected, status, address.c_str(), reason);
    if (status == 0) {
        CBTDevice device(address);
        callbacks()->onDisconnected(device, reason);
    } else
        trace.error(msgDisconnectedFailed);
}

void CSGBluetoothDevice::Evnt_BssGapPairingError(const CHBString &address, const int &reason, int status)
{
    CHBTrace trace(&traceDevice);
    trace.info(msgPairingError, status, address.c_str(), reason);
    if (status == 0) {
        CBTDevice device(address);
        callbacks()->onPairingError(device, reason);
    } else
        trace.error(msgPairingErrorFailed);
}

