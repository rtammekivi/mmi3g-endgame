#ifndef CSGBLUETOOTHMESSAGE_H
#define CSGBLUETOOTHMESSAGE_H

#pragma interface

extern const int emptyStringRep[] __asm__("d_09a31390");

class CHBStreamIn;

class CHBString {
public:
    CHBString() : m_rep(emptyStringRep) {}
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");

private:
    const int *m_rep;
};

class CBTDevice {
public:
    CBTDevice();
    CBTDevice &operator=(const CBTDevice &device) __asm__("FUN_08f6e78c");

private:
    int m_0[5];
};

class CBTClassOfDevice {
public:
    CBTClassOfDevice();
    CBTClassOfDevice &operator=(const CBTClassOfDevice &value) __asm__("FUN_08f6edea");

private:
    unsigned char m_0[4];
};

class CBTLinkPolicy {
public:
    CBTLinkPolicy();
    CBTLinkPolicy &operator=(const CBTLinkPolicy &policy) __asm__("FUN_08fafddc");

private:
    int m_0[4];
};

class CBTProfileIds {
public:
    CBTProfileIds();
    CBTProfileIds &operator=(const CBTProfileIds &ids) __asm__("FUN_08fafe78");

private:
    int m_0[3];
};

class CBTDeviceRecords {
public:
    CBTDeviceRecords();
    CBTDeviceRecords &operator=(const CBTDeviceRecords &records) __asm__("FUN_08fb19bc");

private:
    int m_0[10];
};

class CBTPasskeyStatus {
public:
    CBTPasskeyStatus();
    CBTPasskeyStatus &operator=(const CBTPasskeyStatus &status) __asm__("FUN_08faff8c");

private:
    int m_0[7];
};

class CBTCompleteList {
public:
    CBTCompleteList();
    CBTCompleteList &operator=(const CBTCompleteList &list) __asm__("FUN_08f6e4dc");

private:
    int m_0[23];
};

class CBTInquiryResult {
public:
    CBTInquiryResult();
    CBTInquiryResult &operator=(const CBTInquiryResult &result) __asm__("FUN_08f6e1bc");

private:
    int m_0[20];
};

struct CSGBluetoothAttributes {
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
};

struct CSGBluetoothData {
    CSGBluetoothData(const CSGBluetoothData &other);
    const int &btStatus() const { return m_btStatus; }
    const CBTDevice &deviceAddress() const { return m_deviceAddress; }
    const int &inquiryMode() const { return m_inquiryMode; }
    const CHBString &userFriendlyName() const { return m_userFriendlyName; }
    const CBTClassOfDevice &classOfDevice() const { return m_classOfDevice; }
    const int &accessibleMode() const { return m_accessibleMode; }
    const int &securityMode() const { return m_securityMode; }
    const CBTLinkPolicy &linkPolicy() const { return m_linkPolicy; }
    const CBTLinkPolicy &defaultLinkPolicy() const { return m_defaultLinkPolicy; }
    const int &value76() const { return m_76; }
    const CBTProfileIds &profileIds() const { return m_profileIds; }
    const CBTDeviceRecords &deviceRecords() const { return m_deviceRecords; }
    const CBTPasskeyStatus &passkeyStatus() const { return m_passkeyStatus; }
    const int &value160() const { return m_160; }
    const int &value164() const { return m_164; }
    const int &value168() const { return m_168; }
    const int &value172() const { return m_172; }
    const int &value176() const { return m_176; }
    const int &value180() const { return m_180; }
    const int &value184() const { return m_184; }
    const int &value188() const { return m_188; }
    const int &value192() const { return m_192; }
    const int &value196() const { return m_196; }
    const unsigned short &devicesFound() const { return m_devicesFound; }
    const int &value204() const { return m_204; }
    const CBTCompleteList &completeList() const { return m_completeList; }
    const CBTInquiryResult &inquiryResult() const { return m_inquiryResult; }
    const int &typeOfUpdate() const { return m_typeOfUpdate; }
    const CBTDevice &serviceDevice() const { return m_serviceDevice; }
    const unsigned short &serviceUuid() const { return m_serviceUuid; }
    const int &servicePending() const { return m_servicePending; }
    const int &serviceAccepted() const { return m_serviceAccepted; }
    const int &value416() const { return m_416; }
    const int &connectError() const { return m_connectError; }
    const CBTDeviceRecords &foundRecords() const { return m_foundRecords; }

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

class CSGBluetoothRequest {
public:
    CSGBluetoothRequest();
    CSGBluetoothRequest(CHBStreamIn &stream);

    void setDevice(const CBTDevice &device) { m_device = device; }
    void setPasskey(const CHBString &passkey) { m_passkey = passkey; }
    void setTrusted(const int &trusted) { m_trusted = trusted; }
    void setServiceClass(const int &serviceClass) { m_serviceClass = serviceClass; }
    void setInstance(const unsigned char &instance) { m_instance = instance; }
    void setDisconnectClass(const int &serviceClass) { m_disconnectClass = serviceClass; }
    void setAuthentication(const int &authentication) { m_authentication = authentication; }
    void setMaxResponses(const unsigned char &maxResponses) { m_maxResponses = maxResponses; }
    void setLength(const unsigned short &length) { m_length = length; }
    void setLinkPolicy(const CBTLinkPolicy &policy) { m_linkPolicy = policy; }
    void setDefaultLinkPolicy(const CBTLinkPolicy &policy) { m_defaultLinkPolicy = policy; }
    void setName(const CHBString &name) { m_name = name; }
    void setAnswerDevice(const CBTDevice &device) { m_answerDevice = device; }
    void setAnswerClass(const int &serviceClass) { m_answerClass = serviceClass; }
    void setAnswerInstance(const unsigned char &instance) { m_answerInstance = instance; }
    void setAnswer(const int &answer) { m_answer = answer; }
    void setUuid(const unsigned short &uuid) { m_uuid = uuid; }

private:
    int m_enable;
    CBTDevice m_device;
    CHBString m_passkey;
    int m_trusted;
    CBTDevice m_authenticatedDevice;
    CBTDevice m_removedDevice;
    int m_serviceClass;
    unsigned char m_instance;
    int m_disconnectClass;
    int m_authentication;
    unsigned char m_maxResponses;
    unsigned short m_length;
    int m_abortMode;
    CHBString m_userFriendlyName;
    int m_inquiryMode;
    int m_accessibleMode;
    int m_securityMode;
    CBTLinkPolicy m_linkPolicy;
    CBTLinkPolicy m_defaultLinkPolicy;
    int m_144;
    CBTClassOfDevice m_classOfDevice;
    CHBString m_name;
    CBTDevice m_answerDevice;
    int m_answerClass;
    unsigned char m_answerInstance;
    int m_answer;
    unsigned short m_uuid;
};

class CSGBluetoothRequestMessage {
public:
    CSGBluetoothRequest &data() { return m_data; }
    void setSequence(int sequence) { m_sequence = sequence; }

private:
    char m_0[52];
    int m_sequence;
    CSGBluetoothRequest m_data;
};

#endif
