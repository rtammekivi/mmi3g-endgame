#ifndef CPERSISTENCEPRESCTRL_H
#define CPERSISTENCEPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertFatal(int line, const char *file) __asm__("FUN_08084d14");

extern const char sourceFile[] __asm__("s_096b11d0");
extern const char controllerName[] __asm__("s_096b11ec");

class CHBString {
public:
    CHBString(const char *text);
    CHBString(const CHBString &other);
    ~CHBString();

private:
    const char *m_text;
};

class CPersistenceData {
public:
    CPersistenceData();
    CPersistenceData(const CPersistenceData &other);
    ~CPersistenceData();
    CPersistenceData &operator=(const CPersistenceData &other) __asm__("FUN_08444368");
    char &at(int index) __asm__("FUN_0835cd80");
    const int &size() const { return m_count; }

    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

class CPersistenceIntArray {
public:
    CPersistenceIntArray();
    ~CPersistenceIntArray();
    int size() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CPersistenceStringArray {
public:
    CPersistenceStringArray();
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
    virtual void onDebugCommand();
    int m_4[4];
};

class CSPHPersistenceStub {
public:
    CSPHPersistenceStub();
    virtual ~CSPHPersistenceStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void s4();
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
    virtual void responseWriteIntSet();
    virtual void responseReadIntSet();
    virtual void responseWriteStringSet();
    virtual void responseReadStringSet();
    virtual void responseVisibleSystemLanguages(const CHBString &languages);
    virtual void responseStoreDB(const int &result);
    int m_4[28];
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
    void requestReadBuffer(int nameSpace, long long key) __asm__("FUN_08719718");
};

class CIOCDiagBusClient {
public:
    CIOCDiagBusClient();
    virtual ~CIOCDiagBusClient();
    virtual void onMessage();
    int m_4[26];
};

class CEngineeringAccessPresCtrl {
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

private:
    int m_4[38];
};

class CDTCPresCtrl {
public:
    CDTCPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CDTCPresCtrl();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void requestWriteInt(const long long &key, const int &value);
    virtual void requestReadInt(const long long &key);
    virtual void requestWriteBuffer(const long long &key, const CPersistenceData &data);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestWriteString(const long long &key, const CHBString &text);
    virtual void requestReadString(const long long &key);

private:
    int m_4[51];
};

class CIOCPresCtrl {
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
    int m_4[18];
};

class CDatabaseAccessPresCtrl {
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

private:
    int m_4[23];
};

class CIRCPresCtrl {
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

private:
    int m_4[37];
};

class CRACPresCtrl {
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

private:
    int m_4[12];
};

class CSISAccessPresCtrl {
public:
    CSISAccessPresCtrl(CSPHPersistenceStub *stub);
    virtual ~CSISAccessPresCtrl();
    virtual void requestReadInt(const long long &key);
    virtual void requestReadBuffer(const long long &key);
    virtual void requestReadString(const long long &key);
    virtual void requestReadArray(const long long &key);

private:
    int m_4[39];
};

class CIOCDiagBusCtrl {
public:
    CIOCDiagBusCtrl(CIOCDiagBusClient *client);
    virtual ~CIOCDiagBusCtrl();

private:
    int m_4[6];
};

class CEngineeringSessions {
public:
    CEngineeringSessions(int defaultValue);
    ~CEngineeringSessions();

private:
    int m_count;
    int m_0[4];
};

class CPersistencePresCtrl : public CHBDebugClient,
                             public CSPHPersistenceStub,
                             public CIOCDiagBusClient,
                             public CSPHPersistenceClientBase {
public:
    CPersistencePresCtrl();
    virtual ~CPersistencePresCtrl();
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
