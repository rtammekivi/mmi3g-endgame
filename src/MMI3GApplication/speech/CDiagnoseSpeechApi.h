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
};

struct CSssField {
    CSssField *m_next;
    int m_4[3];
    int m_type;
    union {
        CSssField *m_child;
        const char *m_text;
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
    void stopAudioRecord(const CSpeechIntList &modes, const CHBString &path) __asm__("FUN_086048b0");

private:
    CHBString m_8c;
    CHBString m_service;
    int m_94;
    unsigned char m_isConnected;
    CSpeechIntList m_activeModes;
    short m_ac;
    short m_ae;
    short m_b0;
    int m_b4;
    int m_b8;
    int m_bc;
};

#endif
