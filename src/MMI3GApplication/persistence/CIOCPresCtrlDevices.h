#ifndef CIOCPRESCTRLDEVICES_H
#define CIOCPRESCTRLDEVICES_H

#pragma interface

#include "CPersistencePresCtrl.h"

enum EIOCOperation { READ_INT = 1, WRITE_VALUE = 2, READ_STRING = 3, READ_BUFFER = 5 };
enum EIOCRequestType { WRITE_REQUEST = 1, READ_REQUEST = 2 };

struct SIOCRequest {
    SIOCRequest();
    ~SIOCRequest();
    long long key() const { return m_key; }

    long long m_key;
    int m_id;
    int m_value;
    CPersistenceData m_data;
    CHBString m_text;
    int m_type;
};

class CIOCRequestQueue {
public:
    const int &size() const { return m_count; }
    SIOCRequest &at(int index) __asm__("FUN_089064f4");
    void remove(int first, int last) __asm__("FUN_089065f0");

private:
    int m_count;
    int m_capacity;
    SIOCRequest *m_data;
    SIOCRequest m_default;
};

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

class CIOCPresCtrlFront : public CIOCPresCtrlDevice {
public:
    void processReadString(const long long &key, int queued) __asm__("FUN_089068ec");
    void processReadBuffer(const long long &key, int queued) __asm__("FUN_08906b14");
    void processReadInt(const long long &key, int queued) __asm__("FUN_08906d84");
    void processWriteInt(const long long &key, int value, int queued) __asm__("FUN_08907080");
    void processNextQueueElem() __asm__("FUN_08907260");

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_08905b74");
    void enqueue(const SIOCRequest &request) __asm__("FUN_0890686c");

    int m_4[12];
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

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_089080d4");
    void enqueue(const SIOCRequest &request) __asm__("FUN_089088c8");

    int m_4[12];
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

private:
    int isBusy() const { return m_busy; }
    int isConnected() const { return m_connected; }
    void startTimer(int milliseconds) __asm__("FUN_08909d60");
    void enqueue(const SIOCRequest &request) __asm__("FUN_0890a9cc");

    int m_4[12];
    CSPHPersistenceStub *m_stub;
    COnOffDevice *m_device;
    long long m_key;
    int m_operation;
    CIOCRequestQueue m_queue;
    int m_busy;
    int m_connected;
};

#endif
