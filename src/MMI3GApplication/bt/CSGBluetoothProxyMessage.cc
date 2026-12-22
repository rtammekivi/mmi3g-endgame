/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/bt -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CBTDeviceC1Ev=0x08f6e750 _ZN13CBTLinkPolicyC1Ev=0x08fafdc4 _ZN16CBTClassOfDeviceC1Ev=0x08f6ed60 _ZN13CBTProfileIdsC1Ev=0x08fafe5c _ZN16CBTDeviceRecordsC1Ev=0x08f832f8 _ZN16CBTPasskeyStatusC1Ev=0x08faff34 _ZN15CBTCompleteListC1Ev=0x08f6d7c0 _ZN16CBTInquiryResultC1Ev=0x08f6d6d8 _ZN17CInterfaceVersionD1Ev=0x08084da2 */

#include "CHBProxy.h"
#include "CSGBluetoothMessage.h"

class CSGBluetoothProxyMessage : public CHBProxyMessage {
public:
    const CSGBluetoothData &data() const { return m_data; }
    const int &btStatus() const { return m_data.m_btStatus; }
    const CBTDevice &deviceAddress() const { return m_data.m_deviceAddress; }
    const int &inquiryMode() const { return m_data.m_inquiryMode; }
    const CHBString &userFriendlyName() const { return m_data.m_userFriendlyName; }
    const CBTClassOfDevice &classOfDevice() const { return m_data.m_classOfDevice; }
    const int &accessibleMode() const { return m_data.m_accessibleMode; }
    const int &securityMode() const { return m_data.m_securityMode; }
    const CBTLinkPolicy &linkPolicy() const { return m_data.m_linkPolicy; }
    const CBTLinkPolicy &defaultLinkPolicy() const { return m_data.m_defaultLinkPolicy; }
    const int &value76() const { return m_data.m_76; }
    const CBTPasskeyStatus &passkeyStatus() const { return m_data.m_passkeyStatus; }

private:
    CSGBluetoothData m_data;
};

class CSGBluetoothProxy : public CHBProxy {
public:
    CSGBluetoothProxy(int client, int server);
    void handleMessage(const CSGBluetoothProxyMessage &message) __asm__("FUN_08fb372c");

private:
    int m_btStatus;
    CBTDevice m_deviceAddress;
    int m_inquiryMode;
    CHBString m_userFriendlyName;
    CBTClassOfDevice m_classOfDevice;
    int m_accessibleMode;
    int m_securityMode;
    CBTLinkPolicy m_linkPolicy;
    CBTLinkPolicy m_defaultLinkPolicy;
    int m_76;
    CBTProfileIds m_profileIds;
    CBTDeviceRecords m_deviceRecords;
    CBTPasskeyStatus m_passkeyStatus;
    int m_attributeStates[13];
    int m_requestStates[22];
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    unsigned short m_devicesFound;
    int m_204;
    CBTCompleteList m_completeList;
    CBTInquiryResult m_inquiryResult;
    int m_typeOfUpdate;
    CBTDevice m_serviceDevice;
    unsigned short m_serviceUuid;
    int m_servicePending;
    int m_serviceAccepted;
    int m_416;
    int m_connectError;
    CBTDeviceRecords m_foundRecords;
};

extern const CHBProxyRequestMap requestMap __asm__("d_09d781f0");

void CSGBluetoothProxy::handleMessage(const CSGBluetoothProxyMessage &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned response = id;
    int valid = 0;
    switch (type) {
    case CHBProxyMessage::Attribute:
        valid = 1;
    case CHBProxyMessage::AttributeError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000008:
                m_btStatus = message.btStatus();
                break;
            case 0xc0000001:
                m_deviceAddress = message.deviceAddress();
                break;
            case 0xc0000000:
                m_inquiryMode = message.inquiryMode();
                break;
            case 0xc0000002:
                m_userFriendlyName = message.userFriendlyName();
                break;
            case 0xc0000009:
                m_classOfDevice = message.classOfDevice();
                break;
            case 0xc0000003:
                m_accessibleMode = message.accessibleMode();
                break;
            case 0xc0000004:
                m_securityMode = message.securityMode();
                break;
            case 0xc0000006:
                m_linkPolicy = message.linkPolicy();
                break;
            case 0xc0000005:
                m_defaultLinkPolicy = message.defaultLinkPolicy();
                break;
            case 0xc0000007:
                m_76 = message.value76();
                break;
            case 0xc000000a:
                m_profileIds = message.data().profileIds();
                break;
            case 0xc000000b:
                m_deviceRecords = message.data().deviceRecords();
                break;
            case 0xc000000c:
                m_passkeyStatus = message.passkeyStatus();
                break;
            }
        }
        break;
    case CHBProxyMessage::Response:
        valid = 1;
    case CHBProxyMessage::RequestError:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000010:
                m_160 = message.data().value160();
                m_164 = message.data().value164();
                break;
            case 0x80000006:
                m_168 = message.data().value168();
                break;
            case 0x80000002:
                m_172 = message.data().value172();
                m_176 = message.data().value176();
                break;
            case 0x80000009:
                m_180 = message.data().value180();
                break;
            case 0x80000008:
                m_184 = message.data().value184();
                break;
            case 0x80000000:
                m_188 = message.data().value188();
                break;
            case 0x80000003:
                m_192 = message.data().value192();
                break;
            case 0x80000007:
                m_196 = message.data().value196();
                break;
            case 0x80000001:
                m_devicesFound = message.data().devicesFound();
                break;
            case 0x8000000a:
                m_204 = message.data().value204();
                break;
            case 0x80000004:
                m_completeList = message.data().completeList();
                break;
            case 0x80000005:
                m_inquiryResult = message.data().inquiryResult();
                m_typeOfUpdate = message.data().typeOfUpdate();
                break;
            case 0x8000000b:
                m_serviceDevice = message.data().serviceDevice();
                m_serviceUuid = message.data().serviceUuid();
                m_servicePending = message.data().servicePending();
                break;
            case 0x8000000c:
                m_serviceAccepted = message.data().serviceAccepted();
                break;
            case 0x8000000d:
                m_188 = message.data().value188();
                m_416 = message.data().value416();
                break;
            case 0x8000000e:
                m_192 = message.data().value192();
                break;
            case 0x8000000f:
                m_connectError = message.data().connectError();
                break;
            case 0x80000011:
                m_foundRecords = message.data().foundRecords();
                break;
            }
        }
        break;
    case CHBProxyMessage::RequestRejected:
    case CHBProxyMessage::RequestCancelled: {
        unsigned mapped = requestMap.m_responseIds[id];
        if (mapped < 0xc0000000) {
            setAttributeState(mapped, 1);
            response = mapped;
        }
        break;
    }
    }
    dispatch(response, id, type, message.m_sequence);
}
