#ifndef CMOSTSERVICEIMPL_H
#define CMOSTSERVICEIMPL_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"
#include "../gcf/CGScpApi.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *p) __asm__("FUN_0807e3c4");
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned hbStrlen(const char *s) __asm__("FUN_0804cc08");
char *hbStrcpy(char *d, const char *s) __asm__("FUN_08048cd0");

class CHBMOSTDeviceStub {
public:
    CHBMOSTDeviceStub();
    virtual ~CHBMOSTDeviceStub();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();

private:
    char m_4[104];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    char m_4[16];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processEvent() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_handle != 0; }

private:
    int m_0[3];
    int m_handle;
};

class CMostSession {
public:
    CMostSession(void *reader, void *writer);
    virtual ~CMostSession();

private:
    int m_4[2];
};

#endif
