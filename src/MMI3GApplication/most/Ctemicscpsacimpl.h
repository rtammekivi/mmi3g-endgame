#ifndef CTEMICSCPSACIMPL_H
#define CTEMICSCPSACIMPL_H

#pragma interface

#include "CMostServiceImpl.h"

extern const CHBTraceInfo sacServiceTrace __asm__("d_09d08e80");
extern const CHBTraceInfo sacJobTrace __asm__("d_09d08e8c");

class CtemicSac {
public:
    CtemicSac(const char *device, int flags);
    virtual ~CtemicSac();
    int write(const char *data, unsigned size) __asm__("FUN_0923ac54");
    int close() __asm__("FUN_0923ace4");
    unsigned read(char *data, unsigned size, unsigned *remaining) __asm__("FUN_0923aa98");

private:
    char m_4[16];
};

struct CSACReadData {
    CHBString text;
    CtemicSac *sac;
};

class CSACReadEvent {
public:
    CSACReadEvent();
    void send() __asm__("FUN_089ed294");

    CSACReadData m_data;
};

struct CSACMessageEvent {
    char m_0[20];
    CSACReadData m_data;
};

class CtemicSACJob {
public:
    CtemicSACJob();
    virtual ~CtemicSACJob();
    virtual void j2();
    virtual int execute() __asm__("FUN_089ed2b4");
    void setSac(CtemicSac *sac) __asm__("FUN_089ed088");
    CHBString read(int *ok) __asm__("FUN_089ed0b0");

private:
    char m_4[32];
    CtemicSac *m_sac;
    int m_finished;
    unsigned m_tries;
};

struct CHBJobId {
    CHBJobId(const CHBJobId &id);

    int m_0[2];
};

class CHBThread {
public:
    CHBThread(const char *name, int priority);
    ~CHBThread();
    CHBJobId add(CtemicSACJob *job) __asm__("FUN_08305dac");
    void stop() __asm__("FUN_08c779f8");
    int join() __asm__("FUN_08c7795c");

private:
    char m_0[40];
};

class CtemicscpSACStub {
public:
    CtemicscpSACStub();
    virtual ~CtemicscpSACStub();
    virtual void s2();
    virtual void s3();
    virtual void onMessage(const CSACReadData &data);
    virtual void requestOpen(const CHBString &device);
    virtual void requestSend(const CHBString &data, int sequence);
    virtual void requestClose();
    virtual void responseOpen(const int &result);
    virtual void responseSend(const int &result, const CHBString &data, int sequence);
    virtual void responseClose(const int &result);
    virtual void s11();
    virtual void s12();

private:
    char m_4[112];
};

class CSACEventReceiver {
public:
    CSACEventReceiver();
    virtual ~CSACEventReceiver();
    virtual void processEvent(const CSACMessageEvent &event) = 0;
    void open() __asm__("FUN_089ec988");

private:
    int m_4[3];
};

class Ctemicscpsacimpl : public CtemicscpSACStub, public CHBObject, public CSACEventReceiver {
public:
    Ctemicscpsacimpl();
    virtual ~Ctemicscpsacimpl();
    virtual void requestOpen(const CHBString &device) __asm__("FUN_089ec9a4");
    virtual void requestSend(const CHBString &data, int sequence) __asm__("FUN_089ecb0c");
    virtual void requestClose() __asm__("FUN_089ecb98");
    virtual void processEvent(const CSACMessageEvent &event) __asm__("FUN_089ecc28");

private:
    int mapResult(unsigned result) __asm__("FUN_089ecab0") __attribute__((const));

    CtemicSac *m_sac;
    CtemicSACJob *m_job;
    CHBThread *m_thread;
};

#endif
