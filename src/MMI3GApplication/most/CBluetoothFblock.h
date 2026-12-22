#ifndef CBLUETOOTHFBLOCK_H
#define CBLUETOOTHFBLOCK_H

#pragma interface

#include "CMostProperty.h"

class CBluetoothStatusProperty : public CMostProperty {
public:
    int setState(int state) __asm__("FUN_08fea450");
};

class CBluetoothInquiryProperty : public CMostProperty {
public:
    int duration() __asm__("FUN_08fea9f0");
    int maxResponses() __asm__("FUN_08feaa0c");
    int setResultCount(int count) __asm__("FUN_08feaa28");
};

class CBluetoothRemoveAuthenticationProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08feaf24");
};

class CBluetoothSetPasskeyProperty : public CMostProperty {
public:
    const CHBString &passkey() __asm__("FUN_08feb2bc");
    const CMostPayload &address() __asm__("FUN_08feb2d8");
    int accepted() __asm__("FUN_08feb2f4");
    int stored() __asm__("FUN_08feb310");
};

class CBluetoothConnectDeviceProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fec548");
};

class CBluetoothDisconnectDeviceProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fec7f8");
};

class CBluetoothSetEnableProperty : public CMostProperty {
public:
    int enable() __asm__("FUN_08fed258");
    int setEnabled(int enabled) __asm__("FUN_08fed274");
};

class CBluetoothSetDeviceNameProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fee1a8");
    const CHBString &name() __asm__("FUN_08fee1c4");
};

class CBluetoothSetDeviceTrustProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08feed0c");
    int trusted() __asm__("FUN_08feed28");
};

class CBluetoothServiceListGetProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fef158");
    int setAddress(const CMostPayload &address) __asm__("FUN_08fef174");
    int setServices(const CMostPayload &services) __asm__("FUN_08fef1cc");
};

class CBluetoothBdAddressProperty : public CMostProperty {
public:
    int setAddress(const CMostPayload &address) __asm__("FUN_08fea694");
};

class CBluetoothDeviceListProperty : public CMostProperty {
public:
    int setName(unsigned char index, const CHBString &name) __asm__("FUN_08ff0c98");
    int setAddress(unsigned char index, const CMostPayload &address) __asm__("FUN_08ff0bf8");
    int setDeviceClass(unsigned char index, const CMostPayload &deviceClass) __asm__("FUN_08ff0b58");
    int setState(unsigned char index, int state) __asm__("FUN_08ff0768");
    int setTrust(unsigned char index, int trust) __asm__("FUN_08ff06c4");
    void clear(int index) __asm__("FUN_080a905e");
    int notify(int opType, int position, int count) __asm__("FUN_080ab100");
};

class CBluetoothClassOfDeviceProperty : public CMostProperty {
public:
    const CMostPayload &deviceClass() __asm__("FUN_08feb524");
    int setDeviceClass(const CMostPayload &deviceClass) __asm__("FUN_08feb540");
};

class CBluetoothUserFriendlyNameProperty : public CMostProperty {
public:
    const CHBString &name() __asm__("FUN_08feb6f8");
    int setName(const CHBString &name) __asm__("FUN_08feb714");
};

class CBluetoothPasskeyRequiredProperty : public CMostProperty {
public:
    int setRequired(int required) __asm__("FUN_08feba10");
    int setAddress(const CMostPayload &address) __asm__("FUN_08feba68");
    int setName(const CHBString &name) __asm__("FUN_08febac0");
};

class CBluetoothAccessibleModeProperty : public CMostProperty {
public:
    int visibility() __asm__("FUN_08febc54");
    int setVisibility(int visibility) __asm__("FUN_08febc70");
};

class CBluetoothConnectServiceProperty : public CMostProperty {
public:
    unsigned char profile() __asm__("FUN_08febfa8");
    unsigned char instance() __asm__("FUN_08febfc4");
    const CMostPayload &address() __asm__("FUN_08febfe0");
    const CMostPayload &service() __asm__("FUN_08febffc");
};

class CBluetoothDisconnectServiceProperty : public CMostProperty {
public:
    unsigned char profile() __asm__("FUN_08fec27c");
    unsigned char instance() __asm__("FUN_08fec298");
};

class CBluetoothConnectionsProperty : public CMostProperty {
public:
    int setInstance(unsigned char index, unsigned char instance) __asm__("FUN_08ff0394");
    int setProfile(unsigned char index, unsigned char profile) __asm__("FUN_08ff0438");
    int setDisconnectReason(unsigned char index, unsigned char reason) __asm__("FUN_08ff04dc");
    int setConnectReason(unsigned char index, unsigned char reason) __asm__("FUN_08ff0580");
    int setState(unsigned char index, int state) __asm__("FUN_08ff0624");
    int setAddress(unsigned char index, const CMostPayload &address) __asm__("FUN_08ff0988");
    void clear(int index) __asm__("FUN_080a905e");
    int notify(int opType, int position, int count) __asm__("FUN_080ab100");
    const unsigned char &count() const { return m_count; }

private:
    char m_pad[144];
    unsigned char m_count;
};

class CBluetoothServiceRequestProperty : public CMostProperty {
public:
    int setAddress(const CMostPayload &address) __asm__("FUN_08feca78");
    int setService(const CMostPayload &service) __asm__("FUN_08fecad0");
    int setRequired(int required) __asm__("FUN_08fecb28");
};

class CBluetoothServiceResponseProperty : public CMostProperty {
public:
    unsigned short instance() __asm__("FUN_08fecea0");
    const CMostPayload &address() __asm__("FUN_08fecebc");
    int accepted() __asm__("FUN_08feced8");
    int setAddress(const CMostPayload &address) __asm__("FUN_08fecef4");
    int setAccepted(int accepted) __asm__("FUN_08fecf4c");
};

class CBluetoothCheckAntennaStatusProperty : public CMostProperty {
public:
    int setResult(int result) __asm__("FUN_08fed4e4");
};

class CBluetoothSecurityModeProperty : public CMostProperty {
public:
    int accessibility() __asm__("FUN_08fed6e4");
    int setAccessibility(int accessibility) __asm__("FUN_08fed700");
};

class CBluetoothLinkPolicyProperty : public CMostProperty {
public:
    int profile0() __asm__("FUN_08fed984");
    int profile1() __asm__("FUN_08fed9a0");
    int profile2() __asm__("FUN_08fed9bc");
    int profile3() __asm__("FUN_08fed9d8");
    int profile4() __asm__("FUN_08fed9f4");
    int profile5() __asm__("FUN_08feda10");
    int profile6() __asm__("FUN_08feda2c");
    int profile7() __asm__("FUN_08feda48");
    int setProfile0(int state) __asm__("FUN_08feda64");
    int setProfile1(int state) __asm__("FUN_08fedaa8");
    int setProfile2(int state) __asm__("FUN_08fedaec");
    int setProfile3(int state) __asm__("FUN_08fedb30");
    int setProfile4(int state) __asm__("FUN_08fedb74");
    int setProfile5(int state) __asm__("FUN_08fedbb8");
    int setProfile6(int state) __asm__("FUN_08fedbfc");
    int setProfile7(int state) __asm__("FUN_08fedc40");
};

class CBluetoothConnectionRoleProperty : public CMostProperty {
public:
    int power() __asm__("FUN_08fede2c");
    int setPower(int power) __asm__("FUN_08fede48");
};

class CBluetoothSetDefaultDeviceProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fee750");
    unsigned short instance() __asm__("FUN_08fee76c");
};

class CBluetoothKickDefaultDeviceProperty : public CMostProperty {
public:
    unsigned short instance() __asm__("FUN_08feea14");
};

class CBluetoothInquiryModeProperty : public CMostProperty {
public:
    int autoConnect() __asm__("FUN_08feee80");
    int setAutoConnect(int autoConnect) __asm__("FUN_08feee9c");
};

class CBluetoothHwSwInfoProperty : public CMostProperty {
public:
    int setSoftware(const CHBString &version) __asm__("FUN_08fef450");
    int setHardware(const CHBString &version) __asm__("FUN_08fef4a8");
    int setStack(const CHBString &version) __asm__("FUN_08fef500");
};

class CBluetoothConnectionsStatusListProperty : public CMostProperty {
public:
    int setInstance(unsigned char index, unsigned char instance) __asm__("FUN_08ff01b4");
    int setProfile(unsigned char index, unsigned char profile) __asm__("FUN_08ff0254");
    int setState(unsigned char index, int state) __asm__("FUN_08ff02f4");
    int setAddress(unsigned char index, const CMostPayload &address) __asm__("FUN_08ff080c");
    void clear(int index) __asm__("FUN_080a905e");
    int notify(int opType, int position, int count) __asm__("FUN_080ab100");
    const unsigned char &count() const { return m_count; }

private:
    char m_pad[144];
    unsigned char m_count;
};

class CBluetoothConnectPhoneConnectorProperty : public CMostProperty {
public:
    const CMostPayload &address() __asm__("FUN_08fef808");
    unsigned short instance() __asm__("FUN_08fef824");
};

class CBluetoothDisconnectPhoneConnectorProperty : public CMostProperty {
public:
    unsigned short oldInstance() __asm__("FUN_08fefaa4");
    unsigned short newInstance() __asm__("FUN_08fefac0");
};

class CBluetoothServiceListProperty : public CMostProperty {
public:
    int setAddress(const CMostPayload &address) __asm__("FUN_08fefcfc");
    int setServices(const CMostPayload &services) __asm__("FUN_08fefd54");
};

class CBluetoothFblock {
public:
    void unregisterClient(void *client) __asm__("FUN_0808fecc");

    char m_0[184];
    CBluetoothStatusProperty bluetoothStatus;
    char m_272[316];
    CBluetoothBdAddressProperty bdAddress;
    char m_676[360];
    CBluetoothInquiryProperty inquiry;
    char m_1124[388];
    CBluetoothDeviceListProperty deviceList;
    char m_1600[760];
    CBluetoothRemoveAuthenticationProperty removeAuthentication;
    char m_2448[384];
    CBluetoothSetPasskeyProperty setPasskey;
    char m_2920[472];
    CBluetoothClassOfDeviceProperty classOfDevice;
    char m_3480[360];
    CBluetoothUserFriendlyNameProperty userFriendlyName;
    char m_3928[212];
    CBluetoothPasskeyRequiredProperty passkeyRequired;
    char m_4228[428];
    CBluetoothAccessibleModeProperty accessibleMode;
    char m_4744[188];
    CBluetoothConnectServiceProperty connectService;
    char m_5020[452];
    CBluetoothDisconnectServiceProperty disconnectService;
    char m_5560[316];
    CBluetoothConnectionsProperty connections;
    char m_6112[204];
    CBluetoothConnectDeviceProperty connectDevice;
    char m_6404[384];
    CBluetoothDisconnectDeviceProperty disconnectDevice;
    char m_6876[384];
    CBluetoothServiceRequestProperty serviceRequest;
    char m_7348[484];
    CBluetoothServiceResponseProperty serviceResponse;
    char m_7920[464];
    CBluetoothSetEnableProperty setBluetoothEnable;
    char m_8472[356];
    CBluetoothCheckAntennaStatusProperty checkAntennaStatus;
    char m_8916[292];
    CBluetoothSecurityModeProperty securityMode;
    char m_9296[236];
    CBluetoothLinkPolicyProperty linkPolicy;
    char m_9620[404];
    CBluetoothConnectionRoleProperty connectionRole;
    char m_10112[236];
    CBluetoothSetDeviceNameProperty setDeviceName;
    char m_10436[432];
    CMostProperty addDevice;
    char m_10956[384];
    CBluetoothSetDefaultDeviceProperty setDefaultDevice;
    char m_11428[408];
    CBluetoothKickDefaultDeviceProperty kickDefaultDevice;
    char m_11924[340];
    CBluetoothSetDeviceTrustProperty setDeviceTrust;
    char m_12352[404];
    CBluetoothInquiryModeProperty inquiryMode;
    char m_12844[188];
    CBluetoothServiceListGetProperty serviceListGet;
    char m_13120[404];
    CBluetoothHwSwInfoProperty hwSwInfo;
    char m_13612[388];
    CBluetoothConnectionsStatusListProperty connectionsStatusList;
    char m_14236[172];
    CBluetoothConnectPhoneConnectorProperty connectPhoneConnector;
    char m_14496[384];
    CBluetoothDisconnectPhoneConnectorProperty disconnectPhoneConnector;
    char m_14968[316];
    CBluetoothServiceListProperty serviceList;
};

#endif
