/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#pragma interface

#include "CHBString.h"
#include "CHBProxy.h"

extern const CHBProxyRequestMap bluetoothDeviceRequests __asm__("d_09d78e64");

class CSGBluetoothDeviceMessage : public CHBProxyMessage {
public:
    struct {
        const int &value56() const { return m_value56; }
        const int &value60() const { return m_value60; }
        const int &value64() const { return m_value64; }
        const int &value68() const { return m_value68; }
        const int &value72() const { return m_value72; }
        const CHBString &value76() const { return m_value76; }
        const int &value80() const { return m_value80; }
        const int &value84() const { return m_value84; }
        const int &value88() const { return m_value88; }
        const int &value92() const { return m_value92; }
        const int &value96() const { return m_value96; }
        const int &value100() const { return m_value100; }
        const int &value104() const { return m_value104; }
        const int &value108() const { return m_value108; }
        int m_value56;
        int m_value60;
        int m_value64;
        int m_value68;
        int m_value72;
        CHBString m_value76;
        int m_value80;
        int m_value84;
        int m_value88;
        int m_value92;
        int m_value96;
        int m_value100;
        int m_value104;
        int m_value108;
    } m_data;
};

class CSGBluetoothDeviceProxy : public CHBProxy {
public:
    void handleMessage(const CSGBluetoothDeviceMessage &message) __asm__("FUN_08fd2c60");

private:
    int m_value100;
    int m_value104;
    char m_108[56];
    int m_value164;
    int m_value168;
    int m_value172;
    CHBString m_value176;
    int m_value180;
    int m_value184;
    int m_value188;
    int m_value192;
    int m_value196;
    int m_value200;
    int m_value204;
    int m_value208;
};

void CSGBluetoothDeviceProxy::handleMessage(const CSGBluetoothDeviceMessage &message)
{
    unsigned id = message.m_id;
    unsigned key = id;
    unsigned type = message.m_type;
    int isValid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        isValid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_value100 = message.m_data.value56();
                break;
            case 0xc0000001:
                m_value104 = message.m_data.value60();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        isValid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, isValid ? 2 : 1);
        if (isValid) {
            switch (id) {
            case 0x80000002:
                m_value164 = message.m_data.value64();
                break;
            case 0x80000003:
                m_value168 = message.m_data.value68();
                break;
            case 0x80000004:
                m_value172 = message.m_data.value72();
                break;
            case 0x80000000:
                m_value176 = message.m_data.value76();
                m_value180 = message.m_data.value80();
                break;
            case 0x80000005:
                m_value184 = message.m_data.value84();
                break;
            case 0x80000006:
                m_value188 = message.m_data.value88();
                break;
            case 0x80000007:
                m_value192 = message.m_data.value92();
                break;
            case 0x80000001:
                m_value196 = message.m_data.value96();
                m_value200 = message.m_data.value100();
                break;
            case 0x80000008:
                m_value204 = message.m_data.value104();
                break;
            case 0x80000009:
                m_value208 = message.m_data.value108();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned responseId = bluetoothDeviceRequests.m_responseIds[id];
        if (responseId < 0xc0000000) {
            setAttributeState(responseId, 1);
            key = responseId;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
