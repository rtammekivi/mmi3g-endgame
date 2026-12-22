#ifndef CDIAGHMIMETHODIMPL_H
#define CDIAGHMIMETHODIMPL_H

#pragma interface

#include "CHBTrace.h"

void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbCheckFailed(int kind, int line) __asm__("FUN_08c7b6ec");
extern const char fileName[] __asm__("s_0969f75c");
extern const char persistenceName[] __asm__("s_0969f944");

class CSPHPersistenceData {
public:
    CSPHPersistenceData();
    CSPHPersistenceData(const CSPHPersistenceData &other);
    ~CSPHPersistenceData();
    CSPHPersistenceData &operator=(const CSPHPersistenceData &other) __asm__("FUN_08444368");
    char &at(int index) __asm__("FUN_0835cd80");
    void append(const char &value) __asm__("FUN_0832bf24");
    void resize(int size, const char &value) __asm__("FUN_0837d72c");
    int m_0[4];
};

class CHBString {
public:
    CHBString();
    ~CHBString();
    CHBString &operator=(const CHBString &other) __asm__("FUN_080641d0");
    const char *m_text;
};

class CHBFormatString {
public:
    CHBFormatString(const char *format, ...);
    ~CHBFormatString();
    const char *c_str() const __asm__("FUN_0806da0e");

    char m_buffer[256];
};

class CHBClient_0871a370;
class CDiagHMIMethodImpl;

struct SPersistenceResponse {
    SPersistenceResponse();
    ~SPersistenceResponse();
    int m_nameSpace;
    long long m_key;
    int m_result;
    int m_id;
    CHBString m_string;
    CSPHPersistenceData m_data;
    int m_int;
};

class CSPHPersistenceClientBaseBroker {
public:
    static CSPHPersistenceClientBaseBroker *attach(const char *name) __asm__("FUN_0871951c");
    void requestWriteInt(int nameSpace, long long key, int value) __asm__("FUN_08719684");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestReadData(int nameSpace, long long key) __asm__("FUN_08719718");
    void requestWriteData(int nameSpace, long long key, const CSPHPersistenceData &data) __asm__("FUN_08719c9c");

    const signed char &result() const { return m_result; }
    const long long &key() const { return m_key; }
    const int &nameSpace() const { return m_nameSpace; }
    const int &intValue() const { return m_int; }
    const CSPHPersistenceData &data() const { return m_data; }
    const CHBString &string() const { return m_string; }

    int m_0[27];
    int m_intValidity;
    int m_dataValidity;
    int m_stringValidity;
    int m_78[2];
    int m_nameSpaceValidity;
    int m_keyValidity;
    int m_88[2];
    int m_resultValidity;
    int m_nameSpace;
    long long m_key;
    signed char m_result;
    int m_int;
    CSPHPersistenceData m_data;
    CHBString m_string;
};

struct CPersistenceMessage {
    int m_0[6];
    int m_result;
    int m_id;
};

class CHBClient_0871a370 {
public:
    CHBClient_0871a370();
    virtual ~CHBClient_0871a370();
    virtual void onMessage(CPersistenceMessage *msg);
    int m_4[3];
};

class TDiagPersistenceAgent : public CHBClient_0871a370 {
public:
    typedef void (CDiagHMIMethodImpl::*Callback)(const SPersistenceResponse &response);

    TDiagPersistenceAgent(CDiagHMIMethodImpl *owner, Callback callback);
    virtual ~TDiagPersistenceAgent();
    virtual void onMessage(CPersistenceMessage *msg);
    static TDiagPersistenceAgent *create(CDiagHMIMethodImpl *owner, Callback callback) __asm__("FUN_088c876c");
    void notify(int &registered, int id) __asm__("FUN_088c87b4");
    void readInt(const long long &nameSpace, const long long &key) __asm__("FUN_088c88e0");
    void writeInt(const long long &nameSpace, const long long &key, const int &value) __asm__("FUN_088c8a00");
    void readData(const long long &nameSpace, const long long &key) __asm__("FUN_088c8830");
    void writeData(const long long &nameSpace, const long long &key, const CSPHPersistenceData &data)
        __asm__("FUN_088c87e4");
    void cancelReadInt() __asm__("FUN_088c854c");
    void cancelWriteData() __asm__("FUN_088c8578");
    void cancelReadData() __asm__("FUN_088c8628");
    void cancelWriteInt() __asm__("FUN_088c8654");

    void respond(const SPersistenceResponse &response) __asm__("FUN_088caba0");
    void processEvent(CPersistenceMessage *msg) __asm__("FUN_088cb1ac");
    void handleWriteBufferResponse() __asm__("FUN_088cabd0");
    void handleReadBufferResponse() __asm__("FUN_088cac88");
    void handleWriteIntResponse() __asm__("FUN_088cad6c");
    void handleReadIntResponse() __asm__("FUN_088cae24");
    void handleWriteStringResponse() __asm__("FUN_088caef8");
    void handleReadStringResponse() __asm__("FUN_088cafb0");
    void handleFlushSQLinFlashResponse() __asm__("FUN_088cb094");
    void handleAllErrors(const int &result, const int &id) __asm__("FUN_088cb114");

    CDiagHMIMethodImpl *m_owner;
    Callback m_callback;
    CSPHPersistenceClientBaseBroker *m_broker;
    int m_readInt;
    int m_writeInt;
    int m_readData;
    int m_writeData;
    int m_writeString;
    int m_readString;
};

class CRequest {
public:
    CRequest(int stream);
    CRequest *next() const __asm__("FUN_088c7dc0");
    void setNext(CRequest *next) __asm__("FUN_088c7dd0");

    int m_stream;
    CRequest *m_next;
};

class CRequestQueue {
public:
    CRequestQueue();
    ~CRequestQueue();
    void append(CRequest *request) __asm__("FUN_088c84c8");
    CRequest *remove() __asm__("FUN_088c8374");
    int count() const { return m_count; }

    int m_count;
    CRequest *m_head;
    CRequest *m_tail;
};

struct SMethodQueue {
    SMethodQueue(const int &method, const CRequestQueue &queue);
    SMethodQueue &operator=(const SMethodQueue &other) __asm__("FUN_088ca044");

    int m_method;
    CRequestQueue m_queue;
};

class CMethodQueues {
public:
    CMethodQueues();
    ~CMethodQueues();
    int find(const int &method) __asm__("FUN_088c9094");
    SMethodQueue *at(int index) __asm__("FUN_088c8cb8");
    bool add(const int &method, const CRequestQueue &queue) __asm__("FUN_088ca2c0");

    int m_0[9];
};

class CPendingAttributes {
public:
    CPendingAttributes();
    void set(int bit) __asm__("FUN_088c7e06");
    void clear(int bit) __asm__("FUN_088c7e1a");
    int isEmpty() const __asm__("FUN_088c7df2");

    int m_bits;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int milliseconds, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int m_0[4];
};

class CSPHDiagHMIAttribsImpl {
public:
    virtual ~CSPHDiagHMIAttribsImpl();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void setDeleteMemory(const int &area);
    virtual void a6();
    virtual void setTrafficProgramState(const int &on);
    virtual void setEngineeringMenuState(const int &on);
    virtual void setPopupFlag(const int &on);
    virtual void setMenuTimeOut(int timeOut);

    const int &trafficProgramState() const { return m_trafficProgramState; }
    const int &engineeringMenuState() const { return m_engineeringMenuState; }
    const int &popupFlag() const { return m_popupFlag; }
    const int &menuTimeOut() const { return m_menuTimeOut; }

    int m_4[29];
    int m_trafficProgramState;
    int m_engineeringMenuState;
    int m_popupFlag;
    int m_menuTimeOut;
};

class CSPHDiagHMIMethodsStub {
public:
    CSPHDiagHMIMethodsStub();
    virtual ~CSPHDiagHMIMethodsStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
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
    virtual void responseSetTrafficProgramState(const signed char &result);
    virtual void responseGetTrafficProgramState(const int &state, const signed char &result);
    virtual void responseSetPopupFlag(const signed char &result);
    virtual void responseGetPopupFlag(const int &on, const signed char &result);
    virtual void responseSetMenuTimeOut(const signed char &result);
    virtual void responseGetMenuTimeOut(const int &timeOut, const signed char &result);
    virtual void responseSetEngineeringMenuState(const signed char &result);
    virtual void responseGetEngineeringMenuState(const int &state, const signed char &result);
    virtual void responseSetAllLanguages(const bool &ok);
    virtual void s34();
    virtual void s35();
    virtual void s36();
    int currentStream() __asm__("FUN_0806fb00");
    void activateStream(int stream) __asm__("FUN_0806f7f0");
    void releaseStreams() __asm__("FUN_09177078");
    int m_4[26];
};

class CDiagHMIMethodImpl : public CSPHDiagHMIMethodsStub, public CHBTimerListener {
public:
    CDiagHMIMethodImpl(CSPHDiagHMIAttribsImpl *attribs);
    virtual ~CDiagHMIMethodImpl();
    void processEvent() __asm__("FUN_088c85b0");
    void preInitializeAttributes() __asm__("FUN_088c8920");
    void postInitializeAttributes() __asm__("FUN_088c7e78");
    void processPPCRequests(const SPersistenceResponse &response) __asm__("FUN_088c90f8");
    void requestSetAllLanguages() __asm__("FUN_088c8870");
    void requestStoredMenuTimeOut() __asm__("FUN_088c9d98");
    void requestStoredTrafficProgramState() __asm__("FUN_088c9cb4");
    void requestStoredEngineeringMenuState() __asm__("FUN_088c9e7c");
    void requestStoredPopupOnLanguageSwitch() __asm__("FUN_088c9f60");
    void requestStoreTrafficProgramState(const int &state) __asm__("FUN_088c8a50");
    void requestStoreEngineeringMenuState(const int &state) __asm__("FUN_088c8b64");
    void requestStoreMenuTimeOut(const int &timeOut) __asm__("FUN_088c8ae8");
    void requestStorePopupOnLanguageSwitch(const int &on) __asm__("FUN_088c8bfc");

    CSPHDiagHMIAttribsImpl *m_attribs;
    TDiagPersistenceAgent *m_agent;
    int m_languageResponses;
    CHBTimer *m_timer;
    int m_writeIntRequests;
    int m_readIntRequests;
    int m_writeDataRequests;
    int m_readDataRequests;
    CMethodQueues m_queues;
    CPendingAttributes m_pending;
};

#endif
