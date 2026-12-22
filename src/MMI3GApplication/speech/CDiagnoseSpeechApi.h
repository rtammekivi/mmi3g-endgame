#ifndef CDIAGNOSESPEECHAPI_H
#define CDIAGNOSESPEECHAPI_H

#pragma interface

#include "CHBString.h"

void hbAssert(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

class CSpeechIntList {
public:
    CSpeechIntList();
    CSpeechIntList(int capacity);
    ~CSpeechIntList();
    int count() const { return m_count; }
    const int &operator[](int i) const __asm__("FUN_080d3950");
    int &operator[](int i) __asm__("FUN_0806baf8");
    void append(const int &value) __asm__("FUN_0806bec8");
    void insert(int index, int count, const int &value) __asm__("FUN_0806bdc8");
    int indexOf(const int &value) const __asm__("FUN_08073e94");
    void remove(int first, int last) __asm__("FUN_080dda68");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CSpeechStringList {
public:
    CSpeechStringList(int capacity);
    CSpeechStringList(const CSpeechStringList &list);
    ~CSpeechStringList();
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CDiagnoseSpeechListener {
public:
    virtual ~CDiagnoseSpeechListener();
    virtual void v2();
    virtual int storeClippingCounter(CSpeechStringList counters);
    virtual void v4();
    virtual int storeUtterance(const CHBString &text);
    virtual int storeUtteranceScore(int score);
    virtual int storeIntegrityVersion(const CHBString &version);
    virtual int storeDialogVersion(const CHBString &version);
    virtual int storeG2pError(const CHBString &text);
    virtual int storeCommandCount(unsigned short count);
    virtual int storeTunerCount(unsigned short count);
    virtual int storeAddressCount(unsigned short count);
};

struct CSssField {
    CSssField *m_next;
    int m_4[3];
    int m_type;
    union {
        CSssField *m_child;
        const char *m_text;
        int m_value;
    };
    int m_params;
};

struct CSssStruct;

class CSssApi {
public:
    CSssApi();
    virtual ~CSssApi();

protected:
    CSssStruct *createCall(const char *name) __asm__("FUN_089eb664");
    int executeCall(CSssStruct *call, int flags) __asm__("FUN_089eb9f4");

private:
    int m_4[34];
};

class CDiagnoseSpeechApi : public CSssApi {
public:
    CDiagnoseSpeechApi(const char *thread, const char *service);
    virtual ~CDiagnoseSpeechApi();

    void attach(int session, void *listener) __asm__("FUN_086030f8");
    void startAudioRecord(const CSpeechIntList &modes, const CHBString &path) __asm__("FUN_08604ba8");
    int onSaipEvent(CDiagnoseSpeechListener *listener, CSssField *event) __asm__("FUN_086050c8");
    int deleteVoiceEnrollments(CSssField *event, CDiagnoseSpeechListener *listener) __asm__("FUN_08602b88");
    int syncVoiceEnrollments(CSssField *event, CDiagnoseSpeechListener *listener) __asm__("FUN_08602da4");
    int onReadIntegrityVersion(CDiagnoseSpeechListener *listener, CSssField *event) __asm__("FUN_086031a8");
    int onReadDialogVersion(CDiagnoseSpeechListener *listener, CSssField *event) __asm__("FUN_08603330");
    void registerEvents() __asm__("FUN_08603834");
    int registerSaipEvent() __asm__("FUN_086036d4");
    int parseStartRecognition(CSssField *event, CDiagnoseSpeechListener *listener) __asm__("FUN_08603dc4");
    int errorCode(CSssField *event) __asm__("FUN_08603554");
    void stopAudioRecord(const CSpeechIntList &modes, const CHBString &path) __asm__("FUN_086048b0");

private:
    CHBString m_8c;
    CHBString m_service;
    int m_94;
    unsigned char m_isConnected;
    CSpeechIntList m_activeModes;
    unsigned short m_tunerCount;
    unsigned short m_commandCount;
    unsigned short m_addressCount;
    int m_b4;
    int m_b8;
    int m_bc;
};

#endif
