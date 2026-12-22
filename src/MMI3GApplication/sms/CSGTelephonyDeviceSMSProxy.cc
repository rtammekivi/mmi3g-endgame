/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#pragma interface

#include "CHBString.h"
#include "CHBProxy.h"

extern const CHBProxyRequestMap telephonyDeviceSMSRequests __asm__("d_09d7cc58");

struct CValue1 {
    CValue1 &operator=(const CValue1 &value) __asm__("FUN_084d11dc");
    char m_0[16];
};

struct CValue2 {
    CValue2 &operator=(const CValue2 &value) __asm__("FUN_0832d5f8");
    char m_0[16];
};

struct CValue3 {
    CValue3 &operator=(const CValue3 &value) __asm__("FUN_084d1268");
    char m_0[16];
};

struct CValue4 {
    CValue4 &operator=(const CValue4 &value) __asm__("FUN_084d12f4");
    char m_0[16];
};

class CSGTelephonyDeviceSMSMessage : public CHBProxyMessage {
public:
    struct {
        const int &value56() const { return m_value56; }
        const int &value60() const { return m_value60; }
        const int &value64() const { return m_value64; }
        const int &value68() const { return m_value68; }
        const int &value72() const { return m_value72; }
        const int &value76() const { return m_value76; }
        const CValue1 &value80() const { return m_value80; }
        const CValue2 &value96() const { return m_value96; }
        const CValue2 &value112() const { return m_value112; }
        const CValue3 &value128() const { return m_value128; }
        const CValue2 &value144() const { return m_value144; }
        const CValue2 &value160() const { return m_value160; }
        const CValue4 &value176() const { return m_value176; }
        const int &value192() const { return m_value192; }
        const int &value196() const { return m_value196; }
        const int &value200() const { return m_value200; }
        const int &value204() const { return m_value204; }
        const int &value208() const { return m_value208; }
        const int &value212() const { return m_value212; }
        const int &value216() const { return m_value216; }
        const int &value220() const { return m_value220; }
        const CHBString &value224() const { return m_value224; }
        const int &value228() const { return m_value228; }
        int m_value56;
        int m_value60;
        int m_value64;
        int m_value68;
        int m_value72;
        int m_value76;
        CValue1 m_value80;
        CValue2 m_value96;
        CValue2 m_value112;
        CValue3 m_value128;
        CValue2 m_value144;
        CValue2 m_value160;
        CValue4 m_value176;
        int m_value192;
        int m_value196;
        int m_value200;
        int m_value204;
        int m_value208;
        int m_value212;
        int m_value216;
        int m_value220;
        CHBString m_value224;
        int m_value228;
    } m_data;
};

class CSGTelephonyDeviceSMSProxy : public CHBProxy {
public:
    void handleMessage(const CSGTelephonyDeviceSMSMessage &message) __asm__("FUN_08fe0498");

private:
    int m_value100;
    int m_value104;
    int m_value108;
    int m_value112;
    int m_value116;
    char m_120[92];
    int m_value212;
    CValue1 m_value216;
    CValue2 m_value232;
    CValue2 m_value248;
    CValue3 m_value264;
    CValue2 m_value280;
    CValue2 m_value296;
    CValue4 m_value312;
    int m_value328;
    int m_value332;
    int m_value336;
    int m_value340;
    int m_value344;
    int m_value348;
    int m_value352;
    int m_value356;
    CHBString m_value360;
    int m_value364;
};

void CSGTelephonyDeviceSMSProxy::handleMessage(const CSGTelephonyDeviceSMSMessage &message)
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
            case 0xc0000004:
                m_value104 = message.m_data.value60();
                break;
            case 0xc0000001:
                m_value108 = message.m_data.value64();
                break;
            case 0xc0000002:
                m_value112 = message.m_data.value68();
                break;
            case 0xc0000003:
                m_value116 = message.m_data.value72();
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
            case 0x80000001:
                m_value212 = message.m_data.value76();
                break;
            case 0x80000002:
                m_value212 = message.m_data.value76();
                m_value216 = message.m_data.value80();
                m_value232 = message.m_data.value96();
                break;
            case 0x80000003:
                m_value212 = message.m_data.value76();
                m_value216 = message.m_data.value80();
                m_value248 = message.m_data.value112();
                break;
            case 0x80000004:
                m_value212 = message.m_data.value76();
                m_value264 = message.m_data.value128();
                m_value280 = message.m_data.value144();
                m_value296 = message.m_data.value160();
                break;
            case 0x80000000:
                m_value212 = message.m_data.value76();
                m_value312 = message.m_data.value176();
                break;
            case 0x80000005:
                m_value212 = message.m_data.value76();
                m_value232 = message.m_data.value96();
                break;
            case 0x80000006:
                m_value328 = message.m_data.value192();
                break;
            case 0x80000007:
                m_value212 = message.m_data.value76();
                m_value332 = message.m_data.value196();
                break;
            case 0x80000008:
                m_value212 = message.m_data.value76();
                break;
            case 0x80000009:
                m_value336 = message.m_data.value200();
                m_value340 = message.m_data.value204();
                m_value344 = message.m_data.value208();
                break;
            case 0x8000000a:
                m_value348 = message.m_data.value212();
                m_value352 = message.m_data.value216();
                break;
            case 0x8000000b:
                m_value356 = message.m_data.value220();
                break;
            case 0x8000000c:
                m_value360 = message.m_data.value224();
                m_value364 = message.m_data.value228();
                m_value212 = message.m_data.value76();
                break;
            case 0x8000000d:
                m_value212 = message.m_data.value76();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned responseId = telephonyDeviceSMSRequests.m_responseIds[id];
        if (responseId < 0xc0000000) {
            setAttributeState(responseId, 1);
            key = responseId;
        }
        break;
    }
    }
    dispatch(key, id, type, message.m_sequence);
}
