#ifndef CMOSTBLUETOOTHFBLOCK_H
#define CMOSTBLUETOOTHFBLOCK_H

#pragma interface

class CMostDeviceFblock {
public:
    CMostDeviceFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    virtual ~CMostDeviceFblock();

private:
    int m_4[45];
};

class CBluetoothFblockBluetoothStatus {
public:
    CBluetoothFblockBluetoothStatus();

private:
    int m_0[101];
};

class CBluetoothFblockBdAddress {
public:
    CBluetoothFblockBdAddress();

private:
    int m_0[112];
};

class CBluetoothFblockInquiry {
public:
    CBluetoothFblockInquiry();

private:
    int m_0[119];
};

class CBluetoothFblockDeviceList {
public:
    CBluetoothFblockDeviceList();

private:
    int m_0[106];
};

class CBluetoothFblockCancelAuthentication {
public:
    CBluetoothFblockCancelAuthentication();

private:
    int m_0[106];
};

class CBluetoothFblockRemoveAuthentication {
public:
    CBluetoothFblockRemoveAuthentication();

private:
    int m_0[118];
};

class CBluetoothFblockSetPasskey {
public:
    CBluetoothFblockSetPasskey();

private:
    int m_0[140];
};

class CBluetoothFblockClassOfDevice {
public:
    CBluetoothFblockClassOfDevice();

private:
    int m_0[112];
};

class CBluetoothFblockUserFriendlyName {
public:
    CBluetoothFblockUserFriendlyName();

private:
    int m_0[75];
};

class CBluetoothFblockPasskeyRequired {
public:
    CBluetoothFblockPasskeyRequired();

private:
    int m_0[129];
};

class CBluetoothFblockAccessibleMode {
public:
    CBluetoothFblockAccessibleMode();

private:
    int m_0[69];
};

class CBluetoothFblockConnectService {
public:
    CBluetoothFblockConnectService();

private:
    int m_0[135];
};

class CBluetoothFblockDisconnectService {
public:
    CBluetoothFblockDisconnectService();

private:
    int m_0[101];
};

class CBluetoothFblockConnections {
public:
    CBluetoothFblockConnections();

private:
    int m_0[110];
};

class CBluetoothFblockConnectDevice {
public:
    CBluetoothFblockConnectDevice();

private:
    int m_0[118];
};

class CBluetoothFblockDisconnectDevice {
public:
    CBluetoothFblockDisconnectDevice();

private:
    int m_0[118];
};

class CBluetoothFblockServiceRequest {
public:
    CBluetoothFblockServiceRequest();

private:
    int m_0[143];
};

class CBluetoothFblockServiceResponse {
public:
    CBluetoothFblockServiceResponse();

private:
    int m_0[138];
};

class CBluetoothFblockSetBluetoothEnable {
public:
    CBluetoothFblockSetBluetoothEnable();

private:
    int m_0[111];
};

class CBluetoothFblockCheckAntennaStatus {
public:
    CBluetoothFblockCheckAntennaStatus();

private:
    int m_0[95];
};

class CBluetoothFblockSecurityMode {
public:
    CBluetoothFblockSecurityMode();

private:
    int m_0[81];
};

class CBluetoothFblockLinkPolicy {
public:
    CBluetoothFblockLinkPolicy();

private:
    int m_0[123];
};

class CBluetoothFblockConnectionRole {
public:
    CBluetoothFblockConnectionRole();

private:
    int m_0[81];
};

class CBluetoothFblockSetDeviceName {
public:
    CBluetoothFblockSetDeviceName();

private:
    int m_0[130];
};

class CBluetoothFblockAddDevice {
public:
    CBluetoothFblockAddDevice();

private:
    int m_0[118];
};

class CBluetoothFblockSetDefaultDevice {
public:
    CBluetoothFblockSetDefaultDevice();

private:
    int m_0[124];
};

class CBluetoothFblockKickDefaultDevice {
public:
    CBluetoothFblockKickDefaultDevice();

private:
    int m_0[107];
};

class CBluetoothFblockSetDeviceTrust {
public:
    CBluetoothFblockSetDeviceTrust();

private:
    int m_0[123];
};

class CBluetoothFblockInquiryMode {
public:
    CBluetoothFblockInquiryMode();

private:
    int m_0[69];
};

class CBluetoothFblockServiceListGet {
public:
    CBluetoothFblockServiceListGet();

private:
    int m_0[123];
};

class CBluetoothFblockHwSwInfo {
public:
    CBluetoothFblockHwSwInfo();

private:
    int m_0[119];
};

class CBluetoothFblockConnectionsStatusList {
public:
    CBluetoothFblockConnectionsStatusList();

private:
    int m_0[102];
};

class CBluetoothFblockConnectPhoneConnector {
public:
    CBluetoothFblockConnectPhoneConnector();

private:
    int m_0[118];
};

class CBluetoothFblockDisconnectPhoneConnector {
public:
    CBluetoothFblockDisconnectPhoneConnector();

private:
    int m_0[101];
};

class CBluetoothFblockPhoneConnectorStatus {
public:
    CBluetoothFblockPhoneConnectorStatus();

private:
    int m_0[129];
};

class CMostBluetoothFblock : public CMostDeviceFblock {
public:
    CMostBluetoothFblock(unsigned char id, unsigned instance, void *device, void *client, void *reserved);
    virtual ~CMostBluetoothFblock();

    void addFunctions(unsigned char id, void *reserved) __asm__("FUN_08fefdac");

private:
    CBluetoothFblockBluetoothStatus m_bluetoothStatus;
    CBluetoothFblockBdAddress m_bdAddress;
    CBluetoothFblockInquiry m_inquiry;
    CBluetoothFblockDeviceList m_deviceList;
    CBluetoothFblockCancelAuthentication m_cancelAuthentication;
    CBluetoothFblockRemoveAuthentication m_removeAuthentication;
    CBluetoothFblockSetPasskey m_setPasskey;
    CBluetoothFblockClassOfDevice m_classOfDevice;
    CBluetoothFblockUserFriendlyName m_userFriendlyName;
    CBluetoothFblockPasskeyRequired m_passkeyRequired;
    CBluetoothFblockAccessibleMode m_accessibleMode;
    CBluetoothFblockConnectService m_connectService;
    CBluetoothFblockDisconnectService m_disconnectService;
    CBluetoothFblockConnections m_connections;
    CBluetoothFblockConnectDevice m_connectDevice;
    CBluetoothFblockDisconnectDevice m_disconnectDevice;
    CBluetoothFblockServiceRequest m_serviceRequest;
    CBluetoothFblockServiceResponse m_serviceResponse;
    CBluetoothFblockSetBluetoothEnable m_setBluetoothEnable;
    CBluetoothFblockCheckAntennaStatus m_checkAntennaStatus;
    CBluetoothFblockSecurityMode m_securityMode;
    CBluetoothFblockLinkPolicy m_linkPolicy;
    CBluetoothFblockConnectionRole m_connectionRole;
    CBluetoothFblockSetDeviceName m_setDeviceName;
    CBluetoothFblockAddDevice m_addDevice;
    CBluetoothFblockSetDefaultDevice m_setDefaultDevice;
    CBluetoothFblockKickDefaultDevice m_kickDefaultDevice;
    CBluetoothFblockSetDeviceTrust m_setDeviceTrust;
    CBluetoothFblockInquiryMode m_inquiryMode;
    CBluetoothFblockServiceListGet m_serviceListGet;
    CBluetoothFblockHwSwInfo m_hwSwInfo;
    CBluetoothFblockConnectionsStatusList m_connectionsStatusList;
    CBluetoothFblockConnectPhoneConnector m_connectPhoneConnector;
    CBluetoothFblockDisconnectPhoneConnector m_disconnectPhoneConnector;
    CBluetoothFblockPhoneConnectorStatus m_phoneConnectorStatus;
};

#endif
