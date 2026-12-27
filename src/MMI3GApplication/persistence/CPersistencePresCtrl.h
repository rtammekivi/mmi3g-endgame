#ifndef CPERSISTENCEPRESCTRL_H
#define CPERSISTENCEPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFatal(int line, const char *file) __asm__("FUN_08084d14");

extern const char sourceFile[] __asm__("s_096b11d0");
extern const char controllerName[] __asm__("s_096b11ec");

struct SHBStringRep {
    int m_0[2];
    unsigned m_length;
    unsigned m_size;
    char m_10;
    char m_text[1];
};

extern SHBStringRep emptyRep __asm__("d_09a31390");

extern const char emptyText[] __asm__("d_09a313a1");

class CHBStringIterator {
public:
    CHBStringIterator(const CHBStringIterator &other);
    ~CHBStringIterator() { m_position = emptyText; }
    int operator!=(const CHBStringIterator &other) const { return m_position != other.m_position; }

private:
    const char *m_position;
};

class CHBString {
public:
    CHBString() : m_rep(&emptyRep) {}
    CHBString(const char *text);
    CHBString(unsigned size);
    CHBString(const CHBString &other);
    ~CHBString();
    const char *text() const { return m_rep->m_text; }
    const unsigned &length() const { return m_rep->m_length; }
    unsigned size() const { return m_rep->m_size; }
    int at(int index) const __asm__("FUN_08077918");
    CHBStringIterator find(const CHBString &text) const __asm__("FUN_0806a134");
    CHBStringIterator end() const __asm__("FUN_0806a164");
    CHBString &operator=(const char *text) __asm__("FUN_0806a1b8");
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    int format(char *buffer, int size, const char *text, ...) __asm__("FUN_0807864c");
    int format(const char *text, ...) __asm__("FUN_080786c8");
    CHBString &append(const char *text) __asm__("FUN_08078aec");
    void truncate(int length) __asm__("FUN_080787e0");
    CHBString left(int length) const __asm__("FUN_080793a8");
    CHBString &insert(CHBStringIterator &position, const CHBString &text) __asm__("FUN_0807893c");

private:
    SHBStringRep *m_rep;
};

class CPersistenceData {
public:
    CPersistenceData();
    CPersistenceData(int capacity);
    CPersistenceData(const CPersistenceData &other);
    ~CPersistenceData();
    CPersistenceData &operator=(const CPersistenceData &other) __asm__("FUN_08444368");
    char &at(int index) __asm__("FUN_0835cd80");
    const char &at(int index) const __asm__("FUN_0832be04");
    void append(const char &value) __asm__("FUN_0832bf24");
    void insert(int index, int count, const char *values) __asm__("FUN_0832be38");
    void appendNumber(const unsigned short &value) __asm__("FUN_09078e98");
    void appendString(const CHBString &text) __asm__("FUN_09079160");
    void appendText(const char *text) __asm__("FUN_090790dc");
    void appendInteger(const unsigned &value) __asm__("FUN_09078fa0");
    void appendByte(const unsigned char &value) __asm__("FUN_09079034");
    void terminate() __asm__("FUN_09078e58");
    void removeLast() __asm__("FUN_0890e334");
    unsigned short crc() __asm__("FUN_09079178");
    void resize(int size, const char &value) __asm__("FUN_0837d72c");
    const int &size() const { return m_count; }

    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

class CPersistenceIntArray {
public:
    CPersistenceIntArray();
    CPersistenceIntArray(const CPersistenceIntArray &other);
    ~CPersistenceIntArray();
    int &at(int index) __asm__("FUN_08073230");
    const int &at(int index) const __asm__("FUN_080a0610");
    void append(const int &value) __asm__("FUN_0806dfe8");
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CPersistenceStringArray {
public:
    CPersistenceStringArray();
    CPersistenceStringArray(const CPersistenceStringArray &other);
    void append(const CHBString &value) __asm__("FUN_08064d54");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    ~CPersistenceStringArray();
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    int m_4[4];
};

class CSPHPersistenceStub {
public:
    CSPHPersistenceStub();
    virtual ~CSPHPersistenceStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void mediumChanged(const int &medium);
    virtual void onRequestWriteInt(const int &nameSpace, const long long &key, const int &value);
    virtual void onRequestReadInt(const int &nameSpace, const long long &key);
    virtual void onRequestWriteBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data);
    virtual void onRequestReadBuffer(const int &nameSpace, const long long &key);
    virtual void onRequestWriteString(const int &nameSpace, const long long &key, const CHBString &text);
    virtual void onRequestReadString(const int &nameSpace, const long long &key);
    virtual void onRequestWriteArray(const int &nameSpace, const long long &key, const CPersistenceIntArray &data);
    virtual void onRequestReadArray(const int &nameSpace, const long long &key);
    virtual void onRequestWriteIntSet(const int &nameSpace, const long long &key, const int &count,
                                    const CPersistenceIntArray &data);
    virtual void onRequestReadIntSet(const int &nameSpace, const long long &key, const int &count);
    virtual void onRequestWriteStringSet(const int &nameSpace, const long long &key, const int &count,
                                       const CPersistenceStringArray &data);
    virtual void onRequestReadStringSet(const int &nameSpace, const long long &key, const int &count);
    virtual void onRequestEnterEngineeringSession(const int &session);
    virtual void onRequestExitEngineeringSession(const int &session);
    virtual void onGetVisibleSystemLanguages();
    virtual void onRequestStoreDB();
    virtual void onRequestSetMedium(const int &medium);
    virtual void responseWriteInt(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadInt(const int &nameSpace, const long long &key, const int &value, const int &result);
    virtual void responseWriteBuffer(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data,
                                    const int &result);
    virtual void responseWriteString(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadString(const int &nameSpace, const long long &key, const CHBString &text,
                                    const int &result);
    virtual void responseWriteArray(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadArray(const int &nameSpace, const long long &key, const CPersistenceIntArray &data,
                                   const int &result);
    virtual void responseWriteIntSet(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadIntSet(const int &nameSpace, const long long &key, const CPersistenceIntArray &data,
                                    const int &result);
    virtual void responseWriteStringSet(const int &nameSpace, const long long &key, const int &result);
    virtual void responseReadStringSet(const int &nameSpace, const long long &key,
                                       const CPersistenceStringArray &data, const int &result);
    virtual void responseVisibleSystemLanguages(const CHBString &languages);
    virtual void responseStoreDB(const int &result);
    virtual void s36();
    virtual void s37();
    const int &medium() const { return m_medium; }

private:
    int m_4[26];
    int m_medium;
    int m_70;
};

class CSPHPersistenceClientBase {
public:
    CSPHPersistenceClientBase();
    virtual ~CSPHPersistenceClientBase();
    virtual void onEvent();
    int m_4[3];
};

class CSPHPersistenceClientBaseBroker {
public:
    static CSPHPersistenceClientBaseBroker *attach(const char *name) __asm__("FUN_0871951c");
    static void detach(const char *name) __asm__("FUN_08719578");
    void request(unsigned id, CSPHPersistenceClientBase *client) __asm__("FUN_087195f0");
    void removeClient(CSPHPersistenceClientBase *client) __asm__("FUN_08719618");
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestReadBuffer(int nameSpace, long long key) __asm__("FUN_08719718");
    void requestWriteString(int nameSpace, long long key, const CHBString &text) __asm__("FUN_08719760");
    void requestReadString(int nameSpace, long long key) __asm__("FUN_087197bc");
    void requestReadArray(int nameSpace, long long key) __asm__("FUN_08719804");
    void requestReadIntSet(int nameSpace, long long key, int count) __asm__("FUN_0871984c");
    void requestReadStringSet(int nameSpace, long long key, int count) __asm__("FUN_08719898");
    void requestEnterEngineeringSession(const int &session) __asm__("FUN_087198e4");
    void requestExitEngineeringSession(const int &session) __asm__("FUN_0871991c");
    void getVisibleSystemLanguages() __asm__("FUN_08719954");
    void requestWriteBuffer(int nameSpace, long long key, const CPersistenceData &data) __asm__("FUN_08719c9c");
    void requestWriteIntSet(int nameSpace, long long key, int count, const CPersistenceIntArray &data)
        __asm__("FUN_08719cf8");
    void requestWriteArray(int nameSpace, long long key, const CPersistenceIntArray &data) __asm__("FUN_08719d58");
    void requestWriteStringSet(int nameSpace, long long key, int count, const CPersistenceStringArray &data)
        __asm__("FUN_0871a164");

    const int &nameSpace() const { return m_nameSpace; }
    const long long &key() const { return m_key; }
    const int &result() const { return m_result; }
    const int &intValue() const { return m_int; }
    const CPersistenceData &data() const { return m_data; }
    const CHBString &string() const { return m_string; }
    const CPersistenceIntArray &array() const { return m_array; }
    const CHBString &languages() const { return m_languages; }

private:
    int m_0[37];
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_int;
    CPersistenceData m_data;
    CHBString m_string;
    CPersistenceIntArray m_array;
    int m_cc[8];
    CHBString m_languages;
};

class CIOCDiagBusBroker;
class CSPHIOCDiagBusClient;

struct CPersistenceNotification {
    int m_0[5];
    const CSPHPersistenceClientBaseBroker *m_broker;
    int m_result;
    unsigned m_id;
};

struct CIOCDiagBusNotification {
    int m_0[5];
    const CIOCDiagBusBroker *m_broker;
    int m_result;
    unsigned m_id;
};

class CByteStream {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int write(const void *data, int size);
    int put(const void *data, int size) { return write(data, size); }

    int m_4[2];
    unsigned m_size;
    int m_position;
};

class CByteSource {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int read(void *data, int size);
};

class CDiagBusData {
public:
    CDiagBusData();
    CDiagBusData(int capacity);
    CDiagBusData(const CDiagBusData &other);
    ~CDiagBusData();
    const unsigned char *data() const __asm__("FUN_0807d964");
    const unsigned &size() const { return m_stream.m_size; }
    CByteStream &stream() { return m_stream; }
    CByteSource &source() { return m_source; }
    void rewind() { m_stream.m_position = 0; }
    void clear() __asm__("FUN_0807a1cc");

private:
    CByteSource m_source;
    CByteStream m_stream;
};

class CIOCDiagBusBroker {
public:
    void request(unsigned id, CSPHIOCDiagBusClient *client) __asm__("FUN_08706944");
    void requestIocDiagBus(int key, const CDiagBusData &data) __asm__("FUN_087069c0");
    const int &key() const { return m_key; }
    const CDiagBusData &data() const { return m_data; }

private:
    int m_0[27];
    int m_key;
    CDiagBusData m_data;
};

class CSPHIOCDiagBusClient {
public:
    CSPHIOCDiagBusClient();
    virtual ~CSPHIOCDiagBusClient();
    virtual void onEvent();
    int m_4[3];
};

class CIOCDiagBusClient {
public:
    CIOCDiagBusClient();
    virtual ~CIOCDiagBusClient();
    virtual void onMessage();
    virtual void s3();
    virtual void s4();
    virtual void responseIocDiagBus(const int &key, const CDiagBusData &data);
    virtual void s6();
    virtual void s7();
    int m_4[26];
};

class CPersistenceNotificationConsumer : public CHBDebugClient,
                                         public CSPHPersistenceClientBase,
                                         public CSPHIOCDiagBusClient {
public:
    CPersistenceNotificationConsumer();
    virtual ~CPersistenceNotificationConsumer();
    void processEventExternal(const CPersistenceNotification *event) __asm__("FUN_088f3dfc");
    void processEventInternal(const CIOCDiagBusNotification *event) __asm__("FUN_088f2ad8");
};

class CEngineeringAccess;

class CEngineeringAccessPresCtrl : public CHBDebugClient {
public:
    CEngineeringAccessPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CEngineeringAccessPresCtrl();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_088ff174");
    void requestReadInt(const long long &key) __asm__("FUN_088ff07c");
    void requestWriteBuffer(const long long &key, const CPersistenceData &data) __asm__("FUN_088fefd4");
    void requestReadBuffer(const long long &key) __asm__("FUN_088ff320");
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_088feef4");
    void requestReadString(const long long &key) __asm__("FUN_088fee2c");
    void requestWriteArray(const long long &key, const CPersistenceIntArray &data) __asm__("FUN_088fed84");
    void requestReadArray(const long long &key) __asm__("FUN_088ff25c");
    void clearAllNotification() __asm__("FUN_088fe6ac");

private:
    CEngineeringAccess *access(int id) __asm__("FUN_088fe720");
    void ppcManagement(const long long &key, const char &request) __asm__("FUN_088fec28");

    CSPHPersistenceStub *m_stub;
    CEngineeringAccess *m_access[33];
};

class CErrorMemoryFilter {
public:
    CErrorMemoryFilter();
    ~CErrorMemoryFilter();

private:
    int m_0;
};

class CErrorMemoryIds {
public:
    CErrorMemoryIds();
    ~CErrorMemoryIds();
    void append(const int &id) __asm__("FUN_0806bec8");

private:
    int m_0[4];
};

struct SErrorMemoryBuffer {
    int m_0;
    int m_4;
    const unsigned char *m_data;
};

struct CErrorMemoryRecord {
    const unsigned char *data() const { return m_buffer->m_data; }

    SErrorMemoryBuffer *m_buffer;
};

class CSGErrorMemoryClient;

class CSGErrorMemoryBroker {
public:
    void requestStatusControl(const CErrorMemoryIds &ids, int type, int mode, const int &enabled,
                              const CHBString &client, int count) __asm__("FUN_0902cc10");
    void requestClear(const CErrorMemoryIds &ids, int type, int mode, const int &enabled,
                      const CHBString &client, int count) __asm__("FUN_0902cb80");
    int requestDtc(CSGErrorMemoryClient *client, int id, int type, int mode, const int &status,
                   const CErrorMemoryFilter &filter, int count) __asm__("FUN_0902c64c");
    int requestList(CSGErrorMemoryClient *client, int id, const int &enabled,
                    const CErrorMemoryFilter &filter, int count) __asm__("FUN_0902c6f0");
};

class CHBServiceClient {
public:
    CHBServiceClient();
    virtual ~CHBServiceClient();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void onError(int error);
    virtual void onDtc(int result, const CErrorMemoryRecord &record);
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();

private:
    int m_4[3];
};

class CHBServiceObserver {
public:
    CHBServiceObserver();
    virtual ~CHBServiceObserver();
    virtual void onConnected();
    virtual void onDisconnected();

protected:
    CSGErrorMemoryBroker *m_broker;
    int m_8;
};

class CSGErrorMemoryClient : public CHBServiceClient, public CHBServiceObserver {
public:
    CSGErrorMemoryClient(const char *name);
    virtual ~CSGErrorMemoryClient();
    void requestStatusControl(const CErrorMemoryIds &ids, int type, int mode, const int &enabled,
                              const CHBString &client, int count) __asm__("FUN_088fb298");
    void requestClear(const CErrorMemoryIds &ids, int type, int mode, const int &enabled,
                      const CHBString &client, int count) __asm__("FUN_088fb2d8");
    int requestDtc(int id, int type, int mode, const int &status, const CErrorMemoryFilter &filter, int count)
        __asm__("FUN_088fb318");
    int requestList(int id, const int &enabled, const CErrorMemoryFilter &filter, int count)
        __asm__("FUN_088fb36c");
    int requestDelete(const CErrorMemoryIds &ids) __asm__("FUN_088fb3b8");
};

class CErrorMemoryStatusClient {
public:
    CErrorMemoryStatusClient();
    virtual ~CErrorMemoryStatusClient();
    virtual void a2();
    virtual void a3();
    virtual void onStatus(int result, const CErrorMemoryRecord &record, const int &type);
    virtual void a5();
    virtual void a6();

private:
    int m_4[26];
};

class CDtcRecordList {
public:
    CDtcRecordList();
    ~CDtcRecordList();
    const int &size() const { return m_count; }
    CPersistenceData &at(int index) __asm__("FUN_088fbcc4");
    void append(const CPersistenceData &data) __asm__("FUN_088fc4e0");
    void remove(int index, int count) __asm__("FUN_088fc4fc");

private:
    int m_count;
    int m_capacity;
    CPersistenceData *m_data;
    CPersistenceData m_default;
};

class CDTCPresCtrl : public CErrorMemoryStatusClient, public CSGErrorMemoryClient {
public:
    CDTCPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CDTCPresCtrl();
    virtual void closeSession() __asm__("FUN_088fbe5c");
    virtual void requestWriteInt(const long long &key, const int &value) __asm__("FUN_088fb468");
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key) __asm__("FUN_088fc014");
    virtual void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_088fbcfc");
    virtual void requestReadString(const long long &key);
    virtual void d14();
    virtual void d15();
    virtual void responseGetDtc(int result, const CErrorMemoryRecord &record) __asm__("FUN_088fb940");
    virtual void processError(int error) __asm__("FUN_088fb83c");
    virtual void d18();
    virtual void d19();

    void responseStatus(int result, const CErrorMemoryRecord &record, const int &type) __asm__("FUN_088fc574");
    int getDtc(const int &id) __asm__("FUN_088fb5bc");
    void formatDtc(const unsigned char *record, CPersistenceData &data) __asm__("FUN_088fb694");

private:
    enum { NO_DTC = 279 };

    CSPHPersistenceStub *m_stub;
    int m_8c;
    int m_status;
    int m_pendingDtc;
    int m_selectedDtc;
    int m_nextSubDtc;
    CPersistenceData m_data;
    CDtcRecordList m_records;
    int m_statusControl;
};

class CIOCPresCtrlVersion : public CHBDebugClient {
public:
    CIOCPresCtrlVersion();
    virtual ~CIOCPresCtrlVersion();
    virtual void requestWriteInt(const long long &key, const int &value);
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestWriteString(const long long &key, const CHBString &text);
    virtual void requestReadString(const long long &key);
};

class CIOCPresCtrlDevice : public CHBDebugClient {
public:
    virtual ~CIOCPresCtrlDevice();
    virtual void processNextQueueElem();
    virtual void requestWriteInt(const long long &key, const int &value);
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestWriteString(const long long &key, const CHBString &text);
    virtual void requestReadString(const long long &key);
};

class CIOCPresCtrlLin : public CHBDebugClient {
public:
    virtual ~CIOCPresCtrlLin();
    virtual void processNextQueueElem();
    virtual void processAnyError();
    virtual void requestWriteInt(const long long &key, const int &value);
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestWriteString(const long long &key, const CHBString &text);
    virtual void requestReadString(const long long &key);
};

class CIOCPresCtrl : public CHBDebugClient {
public:
    CIOCPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CIOCPresCtrl();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_088fdbec");
    void requestReadInt(const long long &key) __asm__("FUN_088fded4");
    void requestWriteBuffer(const long long &key, const CPersistenceData &data) __asm__("FUN_088fd7f4");
    void requestReadBuffer(const long long &key) __asm__("FUN_088fe174");
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_088fd694");
    void requestReadString(const long long &key) __asm__("FUN_088fd9ac");
    void requestWriteArray(const long long &key, const CPersistenceIntArray &data) __asm__("FUN_088fd2f4");
    void requestReadArray(const long long &key) __asm__("FUN_088fe0d8");

private:
    CIOCPresCtrlVersion *versionMostData() __asm__("FUN_088fd36c");
    CIOCPresCtrlVersion *hardwareVersionMU() __asm__("FUN_088fd3c4");
    CIOCPresCtrlVersion *softwareVersionMU() __asm__("FUN_088fd41c");
    CIOCPresCtrlVersion *bootloaderIOC() __asm__("FUN_088fd474");
    CIOCPresCtrlVersion *softwareApplication() __asm__("FUN_088fd4cc");
    CIOCPresCtrlDevice *persistence() __asm__("FUN_088fd524");
    CIOCPresCtrlDevice *onOff() __asm__("FUN_088fd580");
    CIOCPresCtrlDevice *gateway() __asm__("FUN_088fd5dc");
    CIOCPresCtrlDevice *front() __asm__("FUN_088fd638");
    CIOCPresCtrlLin *lin() __asm__("FUN_088fd954");
    CIOCPresCtrlVersion *hardwareVersionIOC() __asm__("FUN_088fde14");
    CIOCPresCtrlVersion *softwareVersionIOC() __asm__("FUN_088fde74");

    CSPHPersistenceStub *m_stub;
    CIOCPresCtrlVersion *m_versionMostData;
    CIOCPresCtrlVersion *m_hardwareVersionMU;
    CIOCPresCtrlVersion *m_softwareVersionMU;
    CIOCPresCtrlVersion *m_bootloaderIOC;
    CIOCPresCtrlVersion *m_softwareApplication;
    CIOCPresCtrlDevice *m_persistence;
    CIOCPresCtrlDevice *m_onOff;
    CIOCPresCtrlDevice *m_gateway;
    CIOCPresCtrlDevice *m_front;
    CIOCPresCtrlLin *m_lin;
    CIOCPresCtrlVersion *m_processor;
    CIOCPresCtrlVersion *m_hardwareVersionIOC;
    CIOCPresCtrlVersion *m_softwareVersionIOC;
};

struct sqlite3;
struct sqlite3_stmt;

class CDatabaseAccessJob;

struct SDatabaseAccessJobId {
    SDatabaseAccessJobId();
    SDatabaseAccessJobId(const SDatabaseAccessJobId &other);
    SDatabaseAccessJobId &operator=(const SDatabaseAccessJobId &other)
    {
        m_0 = other.m_0;
        m_4 = other.m_4;
        return *this;
    }

    int m_0;
    int m_4;
};

class CDatabaseAccessJobList {
public:
    SDatabaseAccessJobId append(CDatabaseAccessJob *job) __asm__("FUN_08305dac");

    int m_0[10];
};

class CDatabaseAccessPresCtrl : public CHBDebugClient {
public:
    CDatabaseAccessPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CDatabaseAccessPresCtrl();
    void requestWriteInt(const int &nameSpace, const long long &key, const int &value) __asm__("FUN_088fff3c");
    void requestReadInt(const int &nameSpace, const long long &key) __asm__("FUN_089000c8");
    void requestWriteBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data)
        __asm__("FUN_08901a00");
    void requestReadBuffer(const int &nameSpace, const long long &key) __asm__("FUN_0890182c");
    void requestWriteString(const int &nameSpace, const long long &key, const CHBString &text)
        __asm__("FUN_089002c8");
    void requestReadString(const int &nameSpace, const long long &key) __asm__("FUN_08900488");
    void requestWriteArray(const int &nameSpace, const long long &key, const CPersistenceIntArray &data)
        __asm__("FUN_088ff704");
    void requestReadArray(const int &nameSpace, const long long &key) __asm__("FUN_0890124c");
    void requestWriteIntSet(const int &nameSpace, const long long &key, const int &count,
                            const CPersistenceIntArray &data) __asm__("FUN_08901128");
    void requestReadIntSet(const int &nameSpace, const long long &key, const int &count) __asm__("FUN_0890103c");
    void requestWriteStringSet(const int &nameSpace, const long long &key, const int &count,
                               const CPersistenceStringArray &data) __asm__("FUN_089012e4");
    void requestReadStringSet(const int &nameSpace, const long long &key, const int &count) __asm__("FUN_08900f50");
    int requestStoreDB(int force) __asm__("FUN_08900e1c");
    int requestRestartDB() __asm__("FUN_088ff778");
    void enterDiagnoseMode() __asm__("FUN_08900dd8");
    void exitDiagnoseMode() __asm__("FUN_08900cdc");
    void requestSetMedium(const int &medium) __asm__("FUN_08900b64");
    int checkTable(const char *name) __asm__("FUN_088ff834");
    int integrityCheckDatabase() __asm__("FUN_0890097c");
    int writeBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data)
        __asm__("FUN_08901408");
    int writeInt(const int &nameSpace, const long long &key, const int &value) __asm__("FUN_088ffd40");
    int readInt(const int &nameSpace, const long long &key, int &value) __asm__("FUN_08900004");
    int writeString(const int &nameSpace, const long long &key, const CHBString &text) __asm__("FUN_089001c0");
    int readString(const int &nameSpace, const long long &key, CHBString &text) __asm__("FUN_089003a4");
    int execSqlCommand(const char *command) __asm__("FUN_08900664");
    CSPHPersistenceStub *stub() const { return m_stub; }

private:
    int isValidDatabase(const char *path) __asm__("FUN_088ff97c");
    int checkIntegrity() __asm__("FUN_08900590");
    int createTables() __asm__("FUN_089006e4");
    void copyToRam(const char *path) __asm__("FUN_088ff818");
    void copyToFlash() __asm__("FUN_08900b0c");
    int prepare(const char *update, sqlite3_stmt **statement, const int &nameSpace, const long long &key)
        __asm__("FUN_088ffb8c");
    int select(const char *table, sqlite3_stmt **statement, const int &nameSpace, const long long &key)
        __asm__("FUN_088ffa34");
    int handleDefaultBufferValue(const int &nameSpace, const long long &key) __asm__("FUN_089015a8");
    int handleDefaultIntValue(const int &nameSpace, const long long &key) __asm__("FUN_088ffe14");

    CSPHPersistenceStub *m_stub;
    sqlite3 *m_database;
    int m_open;
    CDatabaseAccessJobList m_jobs;
    SDatabaseAccessJobId m_lastJob;
    int m_50;
    const char *m_writeBuffer;
    int m_58[2];
};

class CDatabaseAccessJob {
public:
    CDatabaseAccessJob();
    virtual ~CDatabaseAccessJob();
    virtual int execute();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    int m_4[8];
};

class CDatabaseAccessRequestWriteStringSetJob : public CDatabaseAccessJob {
public:
    CDatabaseAccessRequestWriteStringSetJob(CDatabaseAccessPresCtrl *owner, int nameSpace, long long key, int count,
        CPersistenceStringArray data);
    virtual ~CDatabaseAccessRequestWriteStringSetJob();
    virtual int execute() __asm__("FUN_08903060");

private:
    CDatabaseAccessPresCtrl *m_owner;
    int m_nameSpace;
    long long m_key;
    int m_count;
    const CPersistenceStringArray m_data;
};

class CDatabaseAccessRequestWriteIntSetJob : public CDatabaseAccessJob {
public:
    CDatabaseAccessRequestWriteIntSetJob(CDatabaseAccessPresCtrl *owner, int nameSpace, long long key, int count,
        CPersistenceIntArray data);
    virtual ~CDatabaseAccessRequestWriteIntSetJob();
    virtual int execute() __asm__("FUN_0890317c");

private:
    CDatabaseAccessPresCtrl *m_owner;
    int m_nameSpace;
    long long m_key;
    int m_count;
    const CPersistenceIntArray m_data;
};

class CDatabaseAccessRequestReadStringSetJob : public CDatabaseAccessJob {
public:
    CDatabaseAccessRequestReadStringSetJob(CDatabaseAccessPresCtrl *owner, int nameSpace, long long key, int count);
    virtual ~CDatabaseAccessRequestReadStringSetJob();
    virtual int execute() __asm__("FUN_08903298");

private:
    CDatabaseAccessPresCtrl *m_owner;
    int m_nameSpace;
    long long m_key;
    int m_count;
};

class CDatabaseAccessRequestReadIntSetJob : public CDatabaseAccessJob {
public:
    CDatabaseAccessRequestReadIntSetJob(CDatabaseAccessPresCtrl *owner, int nameSpace, long long key, int count);
    virtual ~CDatabaseAccessRequestReadIntSetJob();
    virtual int execute() __asm__("FUN_089033b0");

private:
    CDatabaseAccessPresCtrl *m_owner;
    int m_nameSpace;
    long long m_key;
    int m_count;
};

class CHBLogDevInfoEvent {
public:
    int reason() const { return m_reason; }
    const unsigned short &function() const { return m_function; }

private:
    int m_0[5];
    int m_reason;
    unsigned short m_instance;
    unsigned short m_function;
};

class CLogDevClient {
public:
    CLogDevClient();
    virtual ~CLogDevClient();
    virtual void onEvent();
    int m_4[3];
};

class CRemoteAccess {
public:
    virtual ~CRemoteAccess();
    virtual void r2();
    virtual void detach();
    void attach(CLogDevClient *client) __asm__("FUN_08c6dc20");
    void detach(CLogDevClient *client) __asm__("FUN_08c6e32c");
};

class CIRCLogData {
public:
    const CDiagBusData &value() const __asm__("FUN_0809baa4");

private:
    int m_0[6];
};

class CIRCLogWord {
public:
    int value() const __asm__("FUN_0809d2a8");

private:
    int m_0[6];
};

class CIRCLogByte {
public:
    int value() const __asm__("FUN_0809d03c");

private:
    int m_0[6];
};

class CIRCLogAccess : public CRemoteAccess {
public:
    int setCommand(int command) __asm__("FUN_088f7824");
    int setFunction(int function) __asm__("FUN_088f787c");
    int selectFunction(int function) __asm__("FUN_088f7764");
    int selectInstance(unsigned char instance) __asm__("FUN_088f77a4");
    int selectBlock(unsigned short block) __asm__("FUN_088f77e4");
    int request(int mode) __asm__("FUN_08c5ae20");
    int send(int mode) __asm__("FUN_08c65774");

    int m_4[105];
    CIRCLogData m_blockInfo;
    CIRCLogWord m_function;
    CIRCLogByte m_instance;
    CIRCLogWord m_block;
    CIRCLogData m_data;
};

class CIRCLogDevice {
public:
    static CIRCLogDevice *create(int id, CLogDevClient *client, int options) __asm__("FUN_088f87d8");
    CIRCLogAccess *status() __asm__("FUN_090021e8");
    CIRCLogAccess *notification() __asm__("FUN_090021fc");
    CIRCLogAccess *result() __asm__("FUN_09002210");
    CIRCLogAccess *erase() __asm__("FUN_09002224");
    void detach(CLogDevClient *client) __asm__("FUN_08c6f068");
    int isConnected() const { return m_id != 0x7fff; }
    unsigned char block() const { return m_block; }
    unsigned short id() const { return m_id; }
    unsigned char instance() const { return m_instance; }

private:
    int m_0;
    unsigned char m_block;
    unsigned short m_id;
    int m_8[14];
    unsigned char m_instance;
};

struct SIRCLogFile {
    unsigned short id() const { return m_id; }
    unsigned char instance() const { return m_instance; }
    const unsigned &size() const { return m_size; }
    unsigned short blockSize() const { return m_blockSize; }
    unsigned short blockCount() const { return m_blockCount; }

    unsigned short m_id;
    unsigned char m_instance;
    unsigned m_size;
    unsigned short m_blockSize;
    unsigned short m_blockCount;
};

class CIRCLogFileList {
public:
    CIRCLogFileList(int count);
    ~CIRCLogFileList();
    int size() const { return m_count; }
    SIRCLogFile &at(int index) __asm__("FUN_088f835c");
    void resize(int count, const SIRCLogFile &value) __asm__("FUN_088f8c78");
    void append(const SIRCLogFile &file) __asm__("FUN_088f8be8");

private:
    int m_count;
    int m_capacity;
    SIRCLogFile *m_data;
    SIRCLogFile m_default;
};

struct CIRCLogTransfer {
    CIRCLogTransfer();
    unsigned short function() const { return m_function; }

    unsigned short m_function;
    unsigned m_offset;
    unsigned m_length;
    unsigned short m_block;
    unsigned short m_firstBlock;
    unsigned short m_lastBlock;
    CDiagBusData m_data;
    int m_received;
};

class CTriggerList {
public:
    CTriggerList(const CTriggerList &other);
    ~CTriggerList();
    int &at(int index) __asm__("FUN_08113974");

private:
    int m_0[4];
};

class CSPHInfotainmentRecorderClient {
public:
    CSPHInfotainmentRecorderClient();
    virtual ~CSPHInfotainmentRecorderClient();
    virtual void onEvent();
    int m_4[3];
};

class CSPHInfotainmentRecorderBroker {
public:
    static CSPHInfotainmentRecorderBroker *attach(const char *name) __asm__("FUN_0917e318");
    static void detach(const char *name) __asm__("FUN_0917e344");
    void requestSetTrigger(int enabled, const int &trigger) __asm__("FUN_0917e7d0");
    const CTriggerList &triggers() const { return m_triggers; }
    int triggersValidity() const { return m_triggersValidity; }

private:
    int m_0[25];
    CTriggerList m_triggers;
    int m_74[4];
    int m_triggersValidity;
};

class CIRCPresCtrl : public CHBDebugClient, public CLogDevClient, public CSPHInfotainmentRecorderClient {
public:
    CIRCPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CIRCPresCtrl();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_088fa558");
    void requestReadInt(const long long &key) __asm__("FUN_088f9ff0");
    void requestWriteBuffer(const long long &key, const CPersistenceData &data) __asm__("FUN_088f84ec");
    void requestReadBuffer(const long long &key) __asm__("FUN_088f9b68");
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_088f7940");
    void requestReadString(const long long &key) __asm__("FUN_088f79a4");
    void requestWriteArray(const long long &key, const CPersistenceIntArray &data) __asm__("FUN_088f7a34");
    void requestReadArray(const long long &key) __asm__("FUN_088f7a98");

    virtual void processEvent(const CHBLogDevInfoEvent *event) __asm__("FUN_088f9a24");
    virtual void onTriggersChanged() __asm__("FUN_088f7dac");
    void processAnyError(const CHBLogDevInfoEvent *event) __asm__("FUN_088f9970");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_088f8cf4");
    int setNotification(unsigned short device, unsigned short function, const unsigned char mode)
        __asm__("FUN_088fa290");
    bool calculateBlockToSend() __asm__("FUN_088f8394");
    void appendWord(CPersistenceData &data, const unsigned short &value) __asm__("FUN_088f89d4");
    void appendLong(CPersistenceData &data, const int &value) __asm__("FUN_088f8a14");
    void requestTriggers() __asm__("FUN_088f78ec");
    void releaseTriggers() __asm__("FUN_088f7918");

private:
    CSPHPersistenceStub *m_stub;
    CIRCLogDevice *m_device;
    CSPHInfotainmentRecorderBroker *m_recorder;
    int m_status;
    int m_state;
    CIRCLogFileList m_files;
    CIRCLogTransfer m_transfer;
    unsigned short m_deviceId;
    unsigned short m_functionId;
    int m_triggersValid;
};

class CRACLogDevice {
public:
    CRemoteAccess *remoteAccess() __asm__("FUN_092168a8");
    int isConnected() const { return m_id != 0x7fff; }
    unsigned char block() const { return m_block; }
    unsigned short id() const { return m_id; }
    unsigned char instance() const { return m_instance; }

private:
    int m_0;
    unsigned char m_block;
    unsigned short m_id;
    int m_8[14];
    unsigned char m_instance;
};

class CRACPresCtrl : public CHBDebugClient, public CLogDevClient {
public:
    CRACPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CRACPresCtrl();
    void requestWriteInt(const long long &key, const int &value) __asm__("FUN_088f73d0");
    void requestReadInt(const long long &key) __asm__("FUN_088f6818");
    void requestWriteBuffer(const long long &key, const CPersistenceData &data) __asm__("FUN_088f68f4");
    void requestReadBuffer(const long long &key) __asm__("FUN_088f6d64");
    void requestWriteString(const long long &key, const CHBString &text) __asm__("FUN_088f6958");
    void requestReadString(const long long &key) __asm__("FUN_088f69bc");
    void requestWriteArray(const long long &key, const CPersistenceIntArray &data) __asm__("FUN_088f6a4c");
    void requestReadArray(const long long &key) __asm__("FUN_088f6cdc");

    void processEvent(const CHBLogDevInfoEvent *event) __asm__("FUN_088f6bf4");
    void processAnyError(const CHBLogDevInfoEvent *event) __asm__("FUN_088f6b40");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_088f6ab0");
    int setNotification(unsigned short device, unsigned short function, const unsigned char mode)
        __asm__("FUN_088f7108");

private:
    CSPHPersistenceStub *m_stub;
    CRACLogDevice *m_device;
    int m_status;
    unsigned short m_deviceId;
};

class CSISAccessPresCtrl;

class CIntAttribute {
public:
    int value() const __asm__("FUN_0809d514");

private:
    int m_0[6];
};

class CDataAttribute {
public:
    const CDiagBusData &value() const __asm__("FUN_0809baa4");

private:
    int m_0;
};

class CDiagBusAccess : public CRemoteAccess {
public:
    const CIntAttribute &key() const { return m_key; }
    const CDataAttribute &data() const { return m_data; }
    int setKey(int key) __asm__("FUN_088fabac");
    int setData(const CDiagBusData &data) __asm__("FUN_088fabec");
    int send(int mode) __asm__("FUN_08c5ae20");

private:
    int m_4[105];
    CIntAttribute m_key;
    CDataAttribute m_data;
};

class CDiagBusLogDevice {
public:
    CDiagBusAccess *access() __asm__("FUN_08754f44");
};

class CIOCDiagBusCtrl : public CLogDevClient {
public:
    CIOCDiagBusCtrl(CIOCDiagBusClient *client);
    virtual ~CIOCDiagBusCtrl();
    void start() __asm__("FUN_088fac60");
    void requestIocDiagBus(const int &key, const CDiagBusData &data) __asm__("FUN_088fac98");
    void processStatus(const CHBLogDevInfoEvent *event) __asm__("FUN_088fae54");

private:
    CIOCDiagBusClient *m_client;
    CDiagBusLogDevice *m_device;
    int m_connected;
};

class CEngineeringSessions {
public:
    CEngineeringSessions(int defaultValue);
    ~CEngineeringSessions();
    int find(const int &session) const __asm__("FUN_088f4150");
    int indexOf(const int &session) const __asm__("FUN_088f4190");
    const int &at(int index) const __asm__("FUN_088f411c");
    int &at(int index) __asm__("FUN_088f409c");
    bool add(const int &session) __asm__("FUN_088f4bb8");
    void insert(int index, int count, const int *values) __asm__("FUN_088f4ab8");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    int m_allowDuplicates;
};

class CPersistencePresCtrl : public CHBDebugClient,
                             public CSPHPersistenceStub,
                             public CIOCDiagBusClient,
                             public CSPHPersistenceClientBase {
public:
    CPersistencePresCtrl();
    virtual ~CPersistencePresCtrl();
    virtual void onDebugCommand();
    virtual void requestWriteInt(const int &nameSpace, const long long &key, const int &value)
        __asm__("FUN_088f2770");
    virtual void requestReadInt(const int &nameSpace, const long long &key) __asm__("FUN_088f2638");
    virtual void requestWriteBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data)
        __asm__("FUN_088f2460");
    virtual void requestReadBuffer(const int &nameSpace, const long long &key) __asm__("FUN_088f2328");
    virtual void requestWriteString(const int &nameSpace, const long long &key, const CHBString &text)
        __asm__("FUN_088f21a4");
    virtual void requestReadString(const int &nameSpace, const long long &key) __asm__("FUN_088f206c");
    virtual void requestWriteArray(const int &nameSpace, const long long &key, const CPersistenceIntArray &data)
        __asm__("FUN_088f1ebc");
    virtual void requestReadArray(const int &nameSpace, const long long &key) __asm__("FUN_088f38c4");
    virtual void requestWriteIntSet(const int &nameSpace, const long long &key, const int &count,
                                    const CPersistenceIntArray &data) __asm__("FUN_088f1d3c");
    virtual void requestReadIntSet(const int &nameSpace, const long long &key, const int &count)
        __asm__("FUN_088f1cb0");
    virtual void requestWriteStringSet(const int &nameSpace, const long long &key, const int &count,
                                       const CPersistenceStringArray &data) __asm__("FUN_088f1c04");
    virtual void requestReadStringSet(const int &nameSpace, const long long &key, const int &count)
        __asm__("FUN_088f1b78");
    virtual void getVisibleSystemLanguages() __asm__("FUN_088f180c");
    virtual void requestStoreDB() __asm__("FUN_088f1b2c");
    virtual void requestEnterEngineeringSession(const int &session) __asm__("FUN_088f4c2c");
    virtual void requestExitEngineeringSession(const int &session) __asm__("FUN_088f4f2c");
    virtual void requestSetMedium(const int &medium) __asm__("FUN_088f1af8");
    virtual void processEvent(const CPersistenceNotification *event) __asm__("FUN_088f41ec");
    virtual void requestIocDiagBus(const int &key, const CDiagBusData &data) __asm__("FUN_088f2a74");

private:
    CEngineeringAccessPresCtrl *engineering() __asm__("FUN_088f1944");
    CDTCPresCtrl *dtc() __asm__("FUN_088f19b0");
    CIOCPresCtrl *ioc() __asm__("FUN_088f1a1c");
    CDatabaseAccessPresCtrl *database() __asm__("FUN_088f1a84");
    CIRCPresCtrl *irc() __asm__("FUN_088f1ddc");
    CRACPresCtrl *rac() __asm__("FUN_088f1e48");
    CSISAccessPresCtrl *sis() __asm__("FUN_088f18d8");
    CIOCDiagBusCtrl *diagBus() __asm__("FUN_088f29f8");

    CSPHPersistenceClientBaseBroker *m_persistence;
    CSISAccessPresCtrl *m_sis;
    CEngineeringAccessPresCtrl *m_engineering;
    CDTCPresCtrl *m_dtc;
    CIOCPresCtrl *m_ioc;
    CDatabaseAccessPresCtrl *m_database;
    CIRCPresCtrl *m_irc;
    CRACPresCtrl *m_rac;
    CIOCDiagBusCtrl *m_diagBus;
    int m_iocWriteCount;
    CEngineeringSessions m_sessions;
    int m_140;
    int m_languagesRequested;
    int m_regionRequested;
};

#endif
