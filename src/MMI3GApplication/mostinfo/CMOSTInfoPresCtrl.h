#ifndef CMOSTINFOPRESCTRL_H
#define CMOSTINFOPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *fillMemory(void *to, int value, unsigned size) __asm__("FUN_0804b7cc");

extern const unsigned short ownDevice __asm__("d_096a61d2");
extern const unsigned char ownInstance __asm__("d_096a61d0");

struct CHBStringData {
    int m_0[2];
    unsigned m_length;
    int m_c;
    char m_10;
    char m_text[1];
};

extern CHBStringData emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_data(&emptyString) {}
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    CHBString &operator=(const char *text) __asm__("FUN_0806a1b8");
    const char *text() const { return m_data->m_text; }
    unsigned length() const { return m_data->m_length; }

private:
    CHBStringData *m_data;
};

class CPersistenceData {
public:
    CPersistenceData(int capacity);
    CPersistenceData(const CPersistenceData &other);
    ~CPersistenceData();
    CPersistenceData &operator=(const CPersistenceData &other) __asm__("FUN_08444368");
    char &at(int index) __asm__("FUN_0835cd80");
    const char &at(int index) const __asm__("FUN_0832be04");
    void append(const char &value) __asm__("FUN_0832bf24");
    void resize(int count, const char &fill) __asm__("FUN_0837d72c");
    int size() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

class CByteList {
public:
    CByteList();
    CByteList(int capacity);
    ~CByteList();
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    void insert(int index, int count, const unsigned char *values) __asm__("FUN_080669f4");
    int size() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CFBlockList {
public:
    CFBlockList();
    ~CFBlockList();
    void append(const unsigned short &value) __asm__("FUN_08064768");

private:
    int m_0[4];
};

struct SDeviceInfo {
    SDeviceInfo();
    ~SDeviceInfo();

    unsigned short m_deviceId;
    unsigned char m_groupId;
    unsigned char m_instance;

    SDeviceInfo &operator=(const SDeviceInfo &other)
    {
        m_deviceId = other.m_deviceId;
        m_groupId = other.m_groupId;
        m_instance = other.m_instance;
        return *this;
    }
};

struct SNetBlockDeviceInfo {
    unsigned short m_deviceId;
    unsigned char m_groupId;
    unsigned char m_instance;
};

struct SRegistryEntry {
    unsigned short m_0;
    unsigned short m_fblock;
    unsigned short m_deviceId;
};

class CRegistry {
public:
    CRegistry(const CRegistry &other);
    ~CRegistry();
    const SRegistryEntry &at(int index) const __asm__("FUN_08063eb0");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[7];
};

class CRawData {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual int copy(unsigned char *to, int count) const;
    int size() const { return m_count; }

private:
    int m_4[3];
    int m_count;
};

struct CEventMessage {
    int m_0[7];
    unsigned m_id;
};

class CNetBlockClient {
public:
    CNetBlockClient();
    virtual ~CNetBlockClient();
    virtual void onEvent();
    int m_4[3];
};

class CNetBlockBroker {
public:
    static CNetBlockBroker *attach(const char *name) __asm__("FUN_08dea178");
    void request(unsigned id, CNetBlockClient *client) __asm__("FUN_08dea24c");
    int requestDeviceInfo(CNetBlockClient *client, const unsigned char &instance, const int &description)
        __asm__("FUN_08dea2dc");
    const int &result() const { return m_result; }
    const unsigned short &deviceId() const { return m_deviceId; }
    const unsigned char &instance() const { return m_instance; }
    const int &description() const { return m_description; }
    unsigned char nodeCount() const { return m_nodeCount; }
    const int &communicationState() const { return m_communicationState; }
    const SNetBlockDeviceInfo &general() const { return m_general; }
    int nodeCountValidity() const { return m_nodeCountValidity; }
    int communicationStateValidity() const { return m_communicationStateValidity; }
    int generalValidity() const { return m_generalValidity; }
    const SNetBlockDeviceInfo &getGeneral(int &validity) const { validity = m_generalValidity; return m_general; }

    int m_0[25];
    unsigned char m_nodeCount;
    int m_communicationState;
    SNetBlockDeviceInfo m_general;
    int m_70[3];
    int m_nodeCountValidity;
    int m_communicationStateValidity;
    int m_generalValidity;
    int m_88[2];
    int m_resultValidity;
    int m_deviceIdValidity;
    int m_instanceValidity;
    int m_descriptionValidity;
    int m_dataValidity;
    int m_result;
    unsigned short m_deviceId;
    unsigned char m_instance;
    int m_description;
    CRawData m_data;
};

class CServiceClient {
public:
    CServiceClient();
    virtual ~CServiceClient();
    virtual void onEvent();
    int m_4[3];
};

class CServiceBroker {
public:
    static CServiceBroker *attach(const char *name) __asm__("FUN_08089fc0");
    void request(unsigned id, CServiceClient *client) __asm__("FUN_0808a094");
    const CRegistry &publicRegistry() const { return m_publicRegistry; }
    const int &publicRegistryValidity() const { return m_publicRegistryValidity; }
    const CRegistry &getPublicRegistry(int &validity) const { validity = m_publicRegistryValidity; return m_publicRegistry; }

private:
    int m_0[83];
    CRegistry m_publicRegistry;
    int m_16c[24];
    int m_publicRegistryValidity;
};

class CPersistenceClient {
public:
    CPersistenceClient();
    virtual ~CPersistenceClient();
    virtual void onEvent();
    int m_4[3];
};

class CPersistenceBroker {
public:
    static CPersistenceBroker *attach(const char *name) __asm__("FUN_0871951c");
    void request(unsigned id, CPersistenceClient *client) __asm__("FUN_087195f0");
    void readData(int nameSpace, long long key) __asm__("FUN_08719718");
    void readString(int nameSpace, long long key) __asm__("FUN_087197bc");

    int m_0[28];
    int m_dataValidity;
    int m_stringValidity;
    int m_78[2];
    int m_nameSpaceValidity;
    int m_keyValidity;
    int m_88[2];
    int m_resultValidity;
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_intValue;
    CPersistenceData m_data;
    CHBString m_string;
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    virtual void onDebugCommand();
    int m_4[4];
};

class CSPHMOSTInfoStub {
public:
    CSPHMOSTInfoStub();
    virtual ~CSPHMOSTInfoStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void updateNodeCount(unsigned char count) __asm__("FUN_09194c5c");
    virtual void updateCommunicationState(const int &state) __asm__("FUN_09194c24");
    virtual void updateDeviceInfo(const SDeviceInfo &info) __asm__("FUN_09194bc8");
    virtual void onRequestDeviceInfo();
    virtual void onRequestFBlockList();
    virtual void onRequestGroup();
    virtual void responseDeviceInfo(const int &result, const unsigned short &device, const unsigned char &instance,
                                    const int &description, const CByteList &data);
    virtual void responseFBlockList(const int &result, const unsigned short &device, const CFBlockList &fblocks);
    virtual void responseGroup();
    virtual void s13();
    virtual void s14();
    int m_4[32];
};

class CMOSTInfoPresCtrl : public CHBDebugClient,
                          public CSPHMOSTInfoStub,
                          public CNetBlockClient,
                          public CServiceClient,
                          public CPersistenceClient {
public:
    enum { DEVICE_NAME = 0x91, DEVICE_IDENT = 0x99, DEVICE_VERSION = 0x9b, DEVICE_SERIAL = 0xa0, PART_COUNT = 4 };

    CMOSTInfoPresCtrl();
    virtual ~CMOSTInfoPresCtrl();
    virtual void requestDeviceInfo(const unsigned char &instance, const int &description) __asm__("FUN_088d6794");
    virtual void requestFBlockList(const unsigned short &device) __asm__("FUN_088d6ce0");
    virtual void requestGroup();
    virtual void processNetBlockEvent(const CEventMessage *msg) __asm__("FUN_088d66d4");
    virtual void processServiceEvent();
    virtual void processPersistenceEvent();

private:
    void processNodeCount() __asm__("FUN_088d5cd8");
    void processCommunicationState() __asm__("FUN_088d5d28");
    void processDeviceInfoGeneral() __asm__("FUN_088d5dcc");
    void processDeviceInfo() __asm__("FUN_088d6518");
    void processReadString() __asm__("FUN_088d6b5c");
    void processReadBuffer() __asm__("FUN_088d6e58");
    void checkForResponse() __asm__("FUN_088d6994");

    CNetBlockBroker *m_netBlock;
    CServiceBroker *m_service;
    CPersistenceBroker *m_persistence;
    int m_received[PART_COUNT];
    CHBString m_partNumber;
    CHBString m_softwareVersion;
    CHBString m_hardwareVersion;
    CPersistenceData m_versionData;
    int m_valid;
};

#endif
