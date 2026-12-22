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
