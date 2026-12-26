#ifndef CIOCPRESCTRLDEVICES_H
#define CIOCPRESCTRLDEVICES_H

#pragma interface

#include "CPersistencePresCtrl.h"

enum EIOCOperation { READ_INT = 1, WRITE_VALUE = 2, READ_STRING = 3, WRITE_STRING = 4, READ_BUFFER = 5, WRITE_BUFFER = 6, READ_ARRAY = 7, WRITE_ARRAY = 8 };
enum EIOCRequestType { WRITE_REQUEST = 1, READ_REQUEST = 2 };

struct SIOCRequest {
    SIOCRequest();
    ~SIOCRequest();
    long long key() const { return m_key; }

    long long m_key;
    int m_id;
    int m_value;
    CHBString m_text;
    CPersistenceData m_data;
    int m_type;
};

class CIOCRequestQueue {
public:
    const int &size() const { return m_count; }
    SIOCRequest &at(int index) __asm__("FUN_089064f4");
    void remove(int first, int last) __asm__("FUN_089065f0");
    void clear() __asm__("FUN_08916d20");
    void insert(int index, int count, const SIOCRequest &request) __asm__("FUN_089066e4");

private:
    int m_count;
    int m_capacity;
    SIOCRequest *m_data;
    SIOCRequest m_default;
};

class CHBTimerEvent {
public:
    int timer() const { return m_timer; }

private:
    int m_0[5];
    int m_timer;
};

int hbTimerEquals(int timer, int other) __asm__("FUN_080949b0");

class CFrontAccess : public CRemoteAccess {
public:
    int setId(int id) __asm__("FUN_089058d8");
    int setData(const CDiagBusData &data) __asm__("FUN_08905924");
    int send(int mode) __asm__("FUN_08c5ae20");
};

class CGatewayAccess : public CRemoteAccess {
public:
    int setId(int id) __asm__("FUN_08907dbc");
    int setData(const CDiagBusData &data) __asm__("FUN_08907e08");
    int send(int mode) __asm__("FUN_08c5ae20");
};

class COnOffAccess : public CRemoteAccess {
public:
    int setId(int id) __asm__("FUN_08909ac8");
    int setData(const CDiagBusData &data) __asm__("FUN_08909b14");
    int send(int mode) __asm__("FUN_08c5ae20");
};

class CLinAccess : public CRemoteAccess {
public:
    int setId(int id) __asm__("FUN_08917ea0");
    int setData(const CDiagBusData &data) __asm__("FUN_08917eec");
    int send(int mode) __asm__("FUN_08c5ae20");
};

class CPersistenceAccess : public CRemoteAccess {
public:
    int setId(int id) __asm__("FUN_0890c1c8");
    int setData(const CDiagBusData &data) __asm__("FUN_0890c214");
    int send(int mode) __asm__("FUN_08c5ae20");
    int error() const __asm__("FUN_080b40c0");
};

class CFrontDevice {
public:
    CFrontAccess *access() __asm__("FUN_08754f08");
};

class CGatewayDevice {
public:
    CGatewayAccess *access() __asm__("FUN_08754ef4");
};

class COnOffDevice {
public:
    COnOffAccess *access() __asm__("FUN_08754ee0");
};

class CLinDevice {
public:
    CLinAccess *access() __asm__("FUN_08754e2c");
};

class CPersistenceDevice {
public:
    CPersistenceAccess *access() __asm__("FUN_08754e7c");
};

class CIOCPresCtrlFront : public CIOCPresCtrlDevice {
public:
    void processReadString(const long long &key, int queued) __asm__("FUN_089068ec");
    void processReadBuffer(const long long &key, int queued) __asm__("FUN_08906b14");
    void processReadInt(const long long &key, int queued) __asm__("FUN_08906d84");
    void processWriteInt(const long long &key, int value, int queued) __asm__("FUN_08907080");
    void processNextQueueElem() __asm__("FUN_08907260");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_08905dfc");
    void resetRequest() __asm__("FUN_08905970");

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_08905b74");
    void enqueue(const SIOCRequest &request) __asm__("FUN_0890686c");

    int m_14[8];
    CSPHPersistenceStub *m_stub;
    CFrontDevice *m_device;
    long long m_key;
    int m_operation;
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
};

class CIOCPresCtrlGW : public CIOCPresCtrlDevice {
public:
    void processReadBuffer(const long long &key, int queued) __asm__("FUN_08908948");
    void processReadInt(const long long &key, int queued) __asm__("FUN_08908bbc");
    void processWriteString(const long long &key, int queued) __asm__("FUN_08908e08");
    void processNextQueueElem() __asm__("FUN_08908fe0");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_08908304");
    void resetRequest() __asm__("FUN_08907e54");

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_089080d4");
    void enqueue(const SIOCRequest &request) __asm__("FUN_089088c8");

    int m_14[8];
    CSPHPersistenceStub *m_stub;
    CGatewayDevice *m_device;
    long long m_key;
    int m_operation;
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
};

class CIOCPresCtrlOnOff : public CIOCPresCtrlDevice {
public:
    void processReadBuffer(const long long &key, int queued) __asm__("FUN_0890aa40");
    void processReadInt(const long long &key, int queued) __asm__("FUN_0890ac98");
    void processWriteInt(const long long &key, int value, int queued) __asm__("FUN_0890b14c");
    void processNextQueueElem() __asm__("FUN_0890b37c");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_0890a024");
    void resetRequest() __asm__("FUN_08909b60");

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_08909d60");
    void enqueue(const SIOCRequest &request) __asm__("FUN_0890a9cc");

    int m_14[8];
    CSPHPersistenceStub *m_stub;
    COnOffDevice *m_device;
    long long m_key;
    int m_operation;
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
};

class CIOCPresCtrlLinDevices : public CIOCPresCtrlLin {
public:
    void processWriteInt(const long long &key, int value, int queued) __asm__("FUN_08918a8c");
    void processReadBufferLin(const long long &key, int queued) __asm__("FUN_08918d08");
    void processReadStringLin(const long long &key, int queued) __asm__("FUN_08918f9c");
    void processNextQueueElem() __asm__("FUN_089190e4");
    void processTimer(const CHBTimerEvent *event) __asm__("FUN_08919550");
    void processResponseLin(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_08918568");
    void resetRequest() __asm__("FUN_08917f38");

private:
    enum { RESPONSE_TIMER, QUEUE_TIMER };

    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int timer, int milliseconds) __asm__("FUN_08918154");
    void stopTimer(int timer) __asm__("FUN_0891818c");
    void enqueue(const SIOCRequest &request) __asm__("FUN_08918a08");

    int m_14[3];
    CSPHPersistenceStub *m_stub;
    CLinDevice *m_device;
    long long m_key;
    int m_operation;
    char m_expected;
    char m_received;
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
    int m_responseTimer;
    int m_queueTimer;
};

class CMediaRecorderPresCtrl {
public:
    static CMediaRecorderPresCtrl *attach(const char *name) __asm__("FUN_091936e0");
    void requestImportLock(unsigned char lock) __asm__("FUN_091937d0");
};

unsigned short getCRC16(unsigned short crc, const unsigned char *bytes, unsigned short size) __asm__("FUN_09078b24");

class CIOCStartupCtrl {
public:
    int isConnected() const { return m_connected != 0; }

private:
    int m_0[3];
    int m_connected;
};

class CIOCPresCtrlPersistence : public CIOCPresCtrlDevice, public CLogDevClient {
public:
    void processConnected() __asm__("FUN_08915580");
    void requestReadString(const long long &key) __asm__("FUN_08912e2c");
    void processAnyError(const CHBLogDevInfoEvent *event) __asm__("FUN_08916864");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_089157b4");
    void processWriteInt(const long long &key, const int &value, const int queued) __asm__("FUN_08910d9c");
    void processReadInt(const long long &key, int queued) __asm__("FUN_089148d4");
    void processWriteBuffer(const long long &key, const CPersistenceData &data, int queued) __asm__("FUN_089133e4");
    void processReadBuffer(const long long &key, int queued) __asm__("FUN_089140e0");
    void processReadString(const long long &key, int queued) __asm__("FUN_08912b78");
    void processWriteString(const long long &key, const CHBString &text, int queued) __asm__("FUN_08912f30");
    void processNextQueueElem() __asm__("FUN_08911f70");
    void processResponseWriteInt(const unsigned char *data) __asm__("FUN_0890ec50");
    void processResponseDeviceList(const unsigned char *data) __asm__("FUN_0890eb1c");
    void processResponseExtDeviceList(const unsigned char *data) __asm__("FUN_0890ea00");
    void processResponseFunctionList(const unsigned char *data) __asm__("FUN_0890e8e8");
    void processResponseProtocolSwitch(const unsigned char *data) __asm__("FUN_0890e7c4");
    void confirmDeviceList() __asm__("FUN_0890efdc");
    void confirmExtDeviceList() __asm__("FUN_0890ef04");
    void confirmFunctionList() __asm__("FUN_0890ee30");
    void confirmProtocolSwitch() __asm__("FUN_0890ed5c");
    void processResponseDataSetWriteBuffer(const unsigned char *data, int size) __asm__("FUN_0890de20");
    void sendResponseError(int result) __asm__("FUN_0890e070");
    void processTimerEvent(const CHBTimerEvent *event) __asm__("FUN_08916d68");
    void processResponseDataSetReadInt(const unsigned char *data) __asm__("FUN_0890f120");
    void processResponseDataSetReadBuffer(const unsigned char *data, int size) __asm__("FUN_0890fd28");
    void retryRequest() __asm__("FUN_0891533c");

private:
    int dataSetLength(char id) __asm__("FUN_0890dcf4");
    int persistenceKey(char id) __asm__("FUN_0890dae0");
    void finishResponse() __asm__("FUN_0890e76c");
    enum { QUEUE_TIMER = 1, RESPONSE_TIMER = 2, CONNECT_TIMER = 3 };
    enum { BUILD_IN, REQUESTED, CONFIRMED, MASK_COUNT };
    enum { DEVICE_LIST, EXT_DEVICE_LIST, FUNCTION_LIST, PROTOCOL_SWITCH, TEL_SETTINGS, READ_COUNT };

    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    int pendingRead(int index) const { return m_pendingReads[index]; }
    void startTimer(int timer, int milliseconds) __asm__("FUN_0890e3a4");
    void stopTimer(int timer) __asm__("FUN_0890e3e0");
    void enqueue(const SIOCRequest &request) __asm__("FUN_0890fca8");
    void finishRequest(int queued) __asm__("FUN_08912b44");
    void updateDeviceList(const long long &key, const int &value) __asm__("FUN_0890c350");
    void updateExtDeviceList(const long long &key, const int &value) __asm__("FUN_0890c9d0");
    void updateFunctionList(const long long &key, const int &value) __asm__("FUN_0890cba8");
    void updateProtocolSwitch(const long long &key, const int &value) __asm__("FUN_0890cd78");
    void requestDeviceList(const long long &key) __asm__("FUN_0890d2ac");
    void requestExtDeviceList(const long long &key) __asm__("FUN_0890d680");
    void requestFunctionList(const long long &key) __asm__("FUN_0890d78c");
    void requestProtocolSwitch(const long long &key) __asm__("FUN_0890d8a8");
    int carMenuDataset(int key) __asm__("FUN_0890d154");

    int m_24[4];
    CSPHPersistenceStub *m_stub;
    CPersistenceDevice *m_device;
    CMediaRecorderPresCtrl *m_mediaRecorder;
    long long m_key;
    short m_id;
    int m_value;
    CHBString m_text;
    CPersistenceData m_data;
    int m_operation;
    char m_countryVariant;
    char m_steeringWheel;
    char m_configurationLine;
    char m_modelLine;
    char m_vehicleDerivat;
    char m_6d;
    char m_displayCount;
    char m_microphone;
    unsigned m_deviceListMask[MASK_COUNT];
    unsigned char m_extDeviceListMask[MASK_COUNT];
    unsigned char m_functionListMask[MASK_COUNT];
    unsigned short m_protocolSwitchMask[MASK_COUNT];
    int m_telRequests[3];
    int m_pendingReads[READ_COUNT];
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
    CPersistenceData m_deviceData;
    CPersistenceData m_fblockData;
    CPersistenceData m_languageData;
    unsigned char m_telSettings[5];
    unsigned char m_amiAux[3];
    int m_11c[3];
    union {
        CIOCStartupCtrl *m_startup;
        int m_connectTimer;
    };
    char m_12c;
    char m_languageRequests;
    unsigned char m_engineeringData[6];
    unsigned short m_engineeringCount;
    int m_engineeringState;
};

#endif
