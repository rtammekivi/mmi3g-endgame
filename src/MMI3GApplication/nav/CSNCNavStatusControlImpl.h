#ifndef CSNCNAVSTATUSCONTROLIMPL_H
#define CSNCNAVSTATUSCONTROLIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTimer.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"

#pragma interface

class CNavLanguageCode {
public:
    CNavLanguageCode();
    virtual ~CNavLanguageCode();
    void get(unsigned char &language, unsigned char &region, unsigned short &variant) const __asm__("FUN_08e3c038");

private:
    char m_language;
    char m_region;
    short m_variant;
};

class CNavLanguageList {
public:
    CNavLanguageList(int capacity);
    virtual ~CNavLanguageList();

private:
    int m_4[11];
};

class CNavCharacterSetList {
public:
    CNavCharacterSetList();
    virtual ~CNavCharacterSetList();
    int read(const CNavDataBuffer &buffer) __asm__("FUN_08e3f604");

private:
    int m_4[5];
};

class CNavMetricSystemList {
public:
    CNavMetricSystemList();
    virtual ~CNavMetricSystemList();
    int read(const CNavDataBuffer &buffer) __asm__("FUN_08e38c84");

private:
    int m_4[5];
};

struct SNavVersion {
    SNavVersion();
    ~SNavVersion();

    unsigned char m_major;
    unsigned char m_minor;
    unsigned char m_patch;
    unsigned char m_build;
};

struct SNavMdbUpdateInfo {
    SNavMdbUpdateInfo();
    ~SNavMdbUpdateInfo();

    unsigned short m_state;
    int m_isActive;
    unsigned char m_progress;
};

class CNavDateTime {
public:
    CNavDateTime();
    virtual ~CNavDateTime();

    unsigned short m_validParam;
    unsigned short m_year;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    unsigned char m_17;
    unsigned char m_18;
    unsigned char m_19;
};

struct SStatusValuePayload {
    int m_value;
};

struct SStatusStatePayload {
    int m_state;
    int m_raw[11];
};

struct SStatusLanguagePayload {
    int m_language;
    int m_region;
    int m_variant;
};

struct SStatusTriggerPayload {
    int m_kind;
    int m_priority;
    char m_text[256];
};

struct SStatusTextPayload {
    char m_text[512];
};

struct SStatusRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SStatusValuePayload m_value;
        SStatusStatePayload m_state;
        SStatusLanguagePayload m_language;
        SStatusTriggerPayload m_trigger;
        SStatusTextPayload m_command;
        int m_raw[402];
    };
};

struct SStatusResult : public SNavCoreMessage {
    unsigned m_value;
    int m_second;
};

struct SStatusDiskEntry {
    int m_length;
    int m_reserved;
    int m_id;
    char m_name[1];

    const SStatusDiskEntry *next() const __asm__("FUN_08e59d40");
};

struct SStatusDiskList {
    int m_count;

    const SStatusDiskEntry *first() const __asm__("FUN_08e59d2c");
};

struct SStatusDiskResult : public SNavCoreMessage {
    SStatusDiskList m_disks;
};

struct SDateTimePayload {
    int m_validParam;
    unsigned char m_year;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    unsigned char m_17;
    unsigned char m_18;
    unsigned char m_19;
};

struct SDateTimeRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SDateTimePayload m_dateTime;
        int m_raw[9];
    };
};

struct SDateTimeResult : public SNavCoreMessage {
    int m_error;
    SDateTimePayload m_dateTime;
};

struct SMdbFindPayload {
    char m_pattern[256];
};

struct SMdbRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SMdbFindPayload m_find;
        int m_raw[111];
    };
};

struct SMdbUpdateInfoResult : public SNavCoreMessage {
    int m_state;
    int m_isActive;
    int m_progress;
};

struct SMdbErrorResult : public SNavCoreMessage {
    int m_error;
};

struct SMdbResource {
    int m_kind;
    char m_name[256];
    char m_path[256];
    int m_sizeHigh;
    int m_sizeLow;
    int m_timeHigh;
    int m_timeLow;
    int m_flags;
    int m_isValid;
    int m_state;
};

struct SMdbFindResult : public SNavCoreMessage {
    int m_count;
    SMdbResource m_resources[1];
};

class CSNCNavStatusControlImpl;

class CNavStatusRingReader {
public:
    CNavStatusRingReader();
    virtual ~CNavStatusRingReader();
    virtual void readRingSpeicher();
};

class CNavStatusTimerListener {
public:
    CNavStatusTimerListener();
    virtual ~CNavStatusTimerListener();
    virtual void onTimer(const CNavTimerEvent &event);

private:
    int m_4[3];
};

class CNavStatusTimer : public CHBTimer {
public:
    CNavStatusTimer(CNavStatusTimerListener *listener);
    ~CNavStatusTimer();
};

class CNavStatusReceiver {
public:
    CNavStatusReceiver();
    virtual ~CNavStatusReceiver();
    virtual void checkRingSpeicher() __asm__("FUN_081f3c30");

private:
    int m_4[3];
};

class CNavStatusControlDsm : public CNavStatusReceiver, public CNavStatusTimerListener {
public:
    CNavStatusControlDsm(CSNCNavStatusControlImpl *impl);
    virtual ~CNavStatusControlDsm();
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081f3c70");
    void requestMdbFindDatabaseResource(const CHBMessageAddress &client, const CHBString &pattern) __asm__("FUN_081f3f2c");

private:
    void traceEnter() __asm__("FUN_081f38b8");
    void traceLeave() __asm__("FUN_081f38d4");
    void startNotification() __asm__("FUN_081f3c44");
    void readRing() __asm__("FUN_081f3ad0");
    void readMdbUpdateInfo(const SNavCoreMessage *message) __asm__("FUN_081f38f0");
    void readMdbFindDatabaseResource(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f3988");
    void readMdbError(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f3948");

    CNavOrderVector m_auftragVector;
    CSNCNavStatusControlImpl *m_impl;
    CNavStatusTimer m_timer;
};

class CNavStatusControlFromICB : public CNavStatusRingReader {
public:
    CNavStatusControlFromICB(CSNCNavStatusControlImpl *impl);
    virtual ~CNavStatusControlFromICB();
    virtual void readRingSpeicher() __asm__("FUN_081f3770");
    void requestDateTime(const CNavDateTime &dateTime) __asm__("FUN_081f3480");
    void setNotification(int isStopped) __asm__("FUN_081f3784");

private:
    void readRing() __asm__("FUN_081f36c0");
    void readDateTime(const SNavCoreMessage *message) __asm__("FUN_081f35d8");

    CSNCNavStatusControlImpl *m_impl;
};

class CNavStatusObject {
public:
    CNavStatusObject();
    virtual ~CNavStatusObject();

private:
    int m_4[4];
};

class CSNCNavStatusControlStub {
public:
    CSNCNavStatusControlStub();
    virtual ~CSNCNavStatusControlStub();
    virtual void v2();
    virtual void v3();
    virtual void setStateOfOperation(unsigned char state) __asm__("FUN_08e4f5e0");
    virtual void v5();
    virtual void setAvailableUserInterfaceLanguages(const CNavLanguageList &languages) __asm__("FUN_08e4f584");
    virtual void setAvailableDatabaseLanguages(const CNavLanguageList &languages) __asm__("FUN_08e4f554");
    virtual void setAvailableCharacterSets(const CNavCharacterSetList &characterSets) __asm__("FUN_08e4f524");
    virtual void setAvailableMetricSystems(const CNavMetricSystemList &metricSystems) __asm__("FUN_08e4f4f4");
    virtual void setVersion(const SNavVersion &version) __asm__("FUN_08e4f4c4");
    virtual void setDiskStatus(unsigned char status) __asm__("FUN_08e4f488");
    virtual void setDiskKind(unsigned char kind) __asm__("FUN_08e4f44c");
    virtual void setDateTime(const CNavDateTime &dateTime) __asm__("FUN_08e4f41c");
    virtual void setMdbUpdateInfo(const SNavMdbUpdateInfo &info) __asm__("FUN_08e4f3ec");
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void stateOfOperationChangeResult(const CHBMessageAddress &client, const unsigned char &state) __asm__("FUN_08e4ef74");
    virtual void userInterfaceLanguageResult(const CNavLanguageCode &language, const unsigned char &result) __asm__("FUN_08e4eeb4");
    virtual void databaseLanguageResult(const CNavLanguageCode &language, const unsigned char &result) __asm__("FUN_08e4edf4");
    virtual void characterSetResult(const unsigned char &characterSet) __asm__("FUN_08e4ed5c");
    virtual void metricSystemResult(const unsigned char &metricSystem) __asm__("FUN_08e4ecc4");
    virtual void diskInfoResult(const CHBMessageAddress &client, const unsigned char &disk, const CNavDataBuffer &data) __asm__("FUN_08e4ebf4");
    virtual void debugResult(const CHBMessageAddress &client, const CHBString &text) __asm__("FUN_08e4eb34");
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail) __asm__("FUN_08e4ea64");
    virtual void mdbFindDatabaseResourceResult(const CHBMessageAddress &client, const CNavDataBuffer &data) __asm__("FUN_08e4e9a4");
    virtual void v34();
    virtual void v35();
    virtual void v36();
    unsigned char stateOfOperation() const { return m_stateOfOperation; }

private:
    int m_4[26];
    unsigned char m_stateOfOperation;
    int m_112[64];
};

class CSNCNavStatusControlImpl : public CNavStatusObject,
                                 public CSNCNavStatusControlStub,
                                 public CNavStatusRingReader,
                                 public CNavStatusTimerListener {
public:
    CSNCNavStatusControlImpl();
    virtual ~CSNCNavStatusControlImpl();
    virtual void requestStateOfOperationChange(const CHBMessageAddress &client, const unsigned char &state) __asm__("FUN_081f1c50");
    virtual void requestUserInterfaceLanguage(const CNavLanguageCode &language) __asm__("FUN_081f1fb4");
    virtual void requestDatabaseLanguage(const CNavLanguageCode &language) __asm__("FUN_081f1f2c");
    virtual void requestCharacterSet(const unsigned char &characterSet) __asm__("FUN_081f1d20");
    virtual void requestMetricSystem(const unsigned char &metricSystem) __asm__("FUN_081f1db0");
    virtual void requestDiskInfo(const CHBMessageAddress &client, const unsigned char &disk) __asm__("FUN_081f3044");
    virtual void requestACLineCmd(const CHBMessageAddress &client, const CHBString &command) __asm__("FUN_081f2f54");
    virtual void requestDateTime(const CNavDateTime &dateTime) __asm__("FUN_081f1e40");
    virtual void requestMdbFindDatabaseResource(const CHBMessageAddress &client, const CHBString &pattern) __asm__("FUN_081f1e68");
    virtual void requestTriggerCommand(const CHBMessageAddress &client, const unsigned short &kind, const unsigned short &priority,
                                       const CHBString &text) __asm__("FUN_081f2e4c");
    virtual void readRingSpeicher() __asm__("FUN_081f2870");
    virtual void onTimer(const CNavTimerEvent &event) __asm__("FUN_081f2894");

private:
    void setNotification(int isStopped) __asm__("FUN_081f2980");
    void sendLanguageToNavCore(SStatusRequest &message, unsigned char language, unsigned char region, unsigned short variant) __asm__("FUN_081f1e84");
    void readRing() __asm__("FUN_081f260c");
    void readDebug(const SNavCoreMessage *message) __asm__("FUN_081f2180");
    void readCharacterSet(const SNavCoreMessage *message) __asm__("FUN_081f2204");
    void readMetricSystem(const SNavCoreMessage *message) __asm__("FUN_081f2030");
    void readUserInterfaceLanguage(const SNavCoreMessage *message) __asm__("FUN_081f22a0");
    void readDatabaseLanguage(const SNavCoreMessage *message) __asm__("FUN_081f224c");
    void readDatabaseAvailableLanguages(const SNavCoreMessage *message) __asm__("FUN_081f233c");
    void readUserInterfaceAvailableLanguages(const SNavCoreMessage *message) __asm__("FUN_081f22f4");
    void readStateOfOperation(const SNavCoreMessage *message) __asm__("FUN_081f2054");
    void readDiskInfo(const SNavCoreMessage *message) __asm__("FUN_081f2384");
    void readDiskStatus(const SNavCoreMessage *message) __asm__("FUN_081f2108");
    void readTriggerCommand(const SNavCoreMessage *message) __asm__("FUN_081f2574");

    CNavStatusTimer m_timer;
    CNavOrderVector m_auftragVector;
    int m_controlChannel;
    int m_outputChannel;
    CNavStatusControlDsm m_dsm;
    CNavStatusControlFromICB m_fromICB;
    int m_errorCount;
};

extern CNavCoreRingSpeicher statusRingSpeicher __asm__("d_09a769cc");
extern CNavCoreRingSpeicher statusRingSpeicherICB __asm__("d_09a769bc");
extern CNavCoreRingSpeicher statusRingSpeicherDsm __asm__("d_09a769ac");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void copyNavText(char *target, const CHBString &source, int size) __asm__("FUN_08e46550");
void *clearNavMemory(void *data, int value, unsigned size) __asm__("FUN_08defbb0");
void setNavTextEncoding(int encoding) __asm__("FUN_081b0884");

#endif
