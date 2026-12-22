/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBRequestProxy.h"

class CBTDeviceAddress {
public:
    int assign(const CBTDeviceAddress &other) __asm__("FUN_08f6e78c");

private:
    int m_0[5];
};

struct CSGBluetoothDeviceRequestMessage : public CHBRequestMessage {
    CBTDeviceAddress m_device;
    unsigned short m_serviceUuid;
};

class CSGBluetoothDeviceProxyRequests : public CHBRequestProxy {
public:
    int request08(const void *owner, const CBTDeviceAddress &device, const unsigned short &serviceUuid)
        __asm__("FUN_0848a880");

private:
    CSGBluetoothDeviceRequestMessage *createMessage(int kind) __asm__("FUN_0848a664");
};

int CSGBluetoothDeviceProxyRequests::request08(const void *owner, const CBTDeviceAddress &device,
                                               const unsigned short &serviceUuid)
{
    attach(0x80000008, ++m_sequence, owner);
    CSGBluetoothDeviceRequestMessage *message = createMessage(6);
    message->m_device.assign(device);
    message->m_serviceUuid = serviceUuid;
    message->m_sequence = m_sequence;
    post(message);
    return m_sequence;
}
