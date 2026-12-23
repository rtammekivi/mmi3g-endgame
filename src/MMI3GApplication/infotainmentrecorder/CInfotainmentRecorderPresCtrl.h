#ifndef CINFOTAINMENTRECORDERPRESCTRL_H
#define CINFOTAINMENTRECORDERPRESCTRL_H

#pragma interface

#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceDsi __asm__("d_09d01818");

struct CHBStringData {
    int m_0[3];
    int m_length;
    char m_10;
    char m_text[1];
};

extern CHBStringData emptyString __asm__("d_09a31390");

class CHBString {
public:
    CHBString() : m_data(&emptyString) {}
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    const char *text() const { return m_data->m_text; }

private:
    CHBStringData *m_data;
};

class CPersistenceData {
public:
    CPersistenceData();
    CPersistenceData(const CPersistenceData &other);
    ~CPersistenceData();
    CPersistenceData &operator=(const CPersistenceData &other) __asm__("FUN_08444368");
    const char &at(int index) const __asm__("FUN_0835cd80");
    void insert(int index, int count, const char *values) __asm__("FUN_0832be38");
    int size() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    char *m_data;
    char m_default;
};

class CTriggerList {
public:
    CTriggerList();
    ~CTriggerList();
    void insert(int index, int count, const int *values) __asm__("FUN_08116170");

private:
    int m_0[4];
};

class CFunctionList {
public:
    CFunctionList();
    ~CFunctionList();
    void insert(int index, int count, const unsigned short *values) __asm__("FUN_08064668");
    void append(const unsigned short &value) { insert(0, 1, &value); }

private:
    int m_0[4];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer();
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int milliseconds, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int operator==(const CHBTimer &other) const __asm__("FUN_080949b0");

private:
    int m_0[4];
};

struct CTimerMessage {
    int m_0[5];
    const CHBTimer *m_timer;
};

struct CEventMessage {
    int m_0[7];
    unsigned m_id;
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
    static void detach(const char *name) __asm__("FUN_08719578");
    void request(unsigned id, CPersistenceClient *client) __asm__("FUN_087195f0");
    void cancel(unsigned id, CPersistenceClient *client) __asm__("FUN_08719604");
    void removeClient(CPersistenceClient *client) __asm__("FUN_08719618");
    void readInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void readData(int nameSpace, long long key) __asm__("FUN_08719718");
    void readString(int nameSpace, long long key) __asm__("FUN_087197bc");
    void writeData(int nameSpace, long long key, const CPersistenceData &data) __asm__("FUN_08719c9c");
    const int &nameSpace() const { return m_nameSpace; }
    const long long &key() const { return m_key; }
    const int &result() const { return m_result; }
    const int &intValue() const { return m_intValue; }
    const CPersistenceData &data() const { return m_data; }
    const CHBString &string() const { return m_string; }

private:
    int m_0[37];
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_intValue;
    CPersistenceData m_data;
    CHBString m_string;
};

struct SClockDate {
    unsigned char year;
    unsigned char month;
    unsigned char day;
};

struct SClockTime {
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    int extra;
};

class CCarKombiClient {
public:
    CCarKombiClient();
    virtual ~CCarKombiClient();
    virtual void onEvent();
    int m_4[3];
};

class CCarKombiBroker {
public:
    static CCarKombiBroker *attach(const char *name) __asm__("FUN_09157918");
    void detach() __asm__("FUN_0915795c");
    void request(unsigned id, CCarKombiClient *client) __asm__("FUN_091579a4");
    void removeClient(CCarKombiClient *client) __asm__("FUN_091579cc");
    const SClockDate &date() const { return m_date; }
    const SClockTime &time() const { return m_time; }
    const int &dateValidity() const { return m_dateValidity; }
    const int &timeValidity() const { return m_timeValidity; }
    const SClockDate &getDate(int &validity) const { validity = m_dateValidity; return m_date; }
    const SClockTime &getTime(int &validity) const { validity = m_timeValidity; return m_time; }

private:
    int m_0[35];
    SClockDate m_date;
    SClockTime m_time;
    int m_98[78];
    int m_dateValidity;
    int m_timeValidity;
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
    void detach() __asm__("FUN_08dea1ec");
    void request(unsigned id, CNetBlockClient *client) __asm__("FUN_08dea24c");
    void removeClient(CNetBlockClient *client) __asm__("FUN_08dea274");
    const unsigned char &nodeCount() const { return m_nodeCount; }

private:
    int m_0[25];
    unsigned char m_nodeCount;
};

class CDiagnosticsClient {
public:
    CDiagnosticsClient();
    virtual ~CDiagnosticsClient();
    virtual void onEvent();
    int m_4[3];
};

class CDiagnosticsBroker {
public:
    static CDiagnosticsBroker *attach(const char *name) __asm__("FUN_08dec8a4");
    void detach() __asm__("FUN_08dec8d0");
    void request(unsigned id, CDiagnosticsClient *client) __asm__("FUN_08dec918");
    void removeClient(CDiagnosticsClient *client) __asm__("FUN_08dec92c");
    const int &lightOff() const { return m_lightOff; }

private:
    int m_0[36];
    int m_lightOff;
};

class CHBDebugClient {
public:
    CHBDebugClient();
    virtual ~CHBDebugClient();
    virtual void onDebugCommand();
    int m_4[4];
};

class CSPHInfotainmentRecorderStub {
public:
    CSPHInfotainmentRecorderStub();
    virtual ~CSPHInfotainmentRecorderStub();
    virtual void onMessage();
    virtual void onDebugCommand();
    virtual void updateTriggers(const CTriggerList &triggers);
    virtual void updateAvailableFunctions(const CFunctionList &functions) __asm__("FUN_0917ded0");
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    int m_4[36];
};

class CDSIInfotainmentRecorderStub {
public:
    CDSIInfotainmentRecorderStub();
    virtual ~CDSIInfotainmentRecorderStub();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    int m_4[26];
};

void logStartup(int year, int month, int day, int hour, int minute, int second, const char *ident, const char *serial,
                int time, int flags) __asm__("FUN_09027aec");
void applyTriggers(const int *triggers) __asm__("FUN_090289fc");
void logEnvironment(int kind, int value, int time, int flags) __asm__("FUN_09028788");
void logOperatingTime(int minutes, int time, int flags) __asm__("FUN_090279dc");
void logMileage(int kilometers, int time, int flags) __asm__("FUN_090279a0");

class CInfotainmentRecorderPresCtrl : public CHBDebugClient,
                                      public CSPHInfotainmentRecorderStub,
                                      public CDSIInfotainmentRecorderStub,
                                      public CPersistenceClient,
                                      public CCarKombiClient,
                                      public CNetBlockClient,
                                      public CDiagnosticsClient,
                                      public CHBTimerListener {
public:
    CInfotainmentRecorderPresCtrl();
    virtual ~CInfotainmentRecorderPresCtrl();
    virtual void processPersistenceEvent(const CEventMessage *msg) __asm__("FUN_088d1fe8");
    virtual void processCarKombiEvent(const CEventMessage *msg) __asm__("FUN_088d1ddc");
    virtual void processDiagnosticsEvent(const CEventMessage *msg) __asm__("FUN_088d0fb4");
    virtual void processNetBlockInformationEvent(const CEventMessage *msg) __asm__("FUN_088d104c");
    virtual void processTimerEvent(const CTimerMessage *msg) __asm__("FUN_088d0e4c");
    virtual void requestLogStart();
    virtual void requestLogClock(const unsigned char &hour, const unsigned char &minute, const unsigned char &second,
                                 const unsigned char &day, const unsigned &source) __asm__("FUN_088d11b8");
    virtual void requestLogState(const int &component, const int &state, const int &value) __asm__("FUN_088d1200");
    virtual void requestLogMessage(const int &component, const int &level, const int &code, const int &line,
                                   const int &count, const int &flags, const CHBString &text) __asm__("FUN_088d1230");
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void r15();
    virtual void r16();
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void r20();
    virtual void r21();
    virtual void requestEnableTrigger(const int &enabled, const int &trigger) __asm__("FUN_088d1ca0");
    virtual void requestLogInit(const unsigned short &function) __asm__("FUN_088d1444");
    virtual void r24();
    virtual void requestLogEnvironment(const unsigned &kind) __asm__("FUN_088d1500");

private:
    enum { TRIGGER_COUNT = 64, SERIAL_LENGTH = 20 };

    CPersistenceBroker *m_persistence;
    CCarKombiBroker *m_carKombi;
    CNetBlockBroker *m_netBlock;
    CDiagnosticsBroker *m_diagnostics;
    int m_triggers[TRIGGER_COUNT];
    int m_year;
    int m_month;
    int m_day;
    int m_hour;
    int m_minute;
    int m_second;
    unsigned char m_nodeCount;
    int m_timeValid;
    int m_dateValid;
    int m_recorderReady;
    int m_identRead;
    int m_serialRead;
    int m_triggersRead;
    int m_operatingTimeRead;
    int m_mileageRead;
    CHBString m_ident;
    CPersistenceData m_serial;
    CHBTimer m_environmentTimer;
    CHBTimer m_recorderTimer;
};

#endif
