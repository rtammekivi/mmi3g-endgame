#ifndef CINTERNALDRIVEWORKER_H
#define CINTERNALDRIVEWORKER_H
#pragma interface

#include "CHBTrace.h"

struct CDriveDiscInfo {
    unsigned m_type;
    int m_4[47];
};

struct CDriveLoaderInfo {
    unsigned m_mechanicalStatus;
    unsigned m_discStatus;
    int m_doorStatus;
    unsigned char m_slotCount;
    unsigned char m_currentSlot;
    unsigned m_slotStatus[10];
    CDriveDiscInfo m_discInfo;
    int m_temperatureInfo;
    int m_temperature;
    int m_errorCode;
    int m_changeMask;
    unsigned char m_flags;
};

enum EDriveLoaderEvent { DRIVELOADEREVENT_INFO = 0, DRIVELOADEREVENT_ERROR = 10 };

class CDriveLoaderMessage {
public:
    CDriveLoaderMessage(const CDriveLoaderInfo &info, const int &event);
    virtual ~CDriveLoaderMessage();
    void post() __asm__("FUN_083d0050");

private:
    CDriveLoaderInfo m_info;
    int m_event;
};

class CIODevice {
public:
    CIODevice();
    ~CIODevice();
    int open(const char *name, int flags) __asm__("FUN_0807ff70");
    int control(unsigned command, void *data, int size, int *info, unsigned timeout) __asm__("FUN_0808028c");
    int close() __asm__("FUN_0808001c");
    int error() __asm__("FUN_08082e10");

private:
    int m_0[3];
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int execute();

private:
    int m_4[10];
};

class CInternalDriveWorker : public CHBWorkerThread {
public:
    CInternalDriveWorker(void *owner);
    virtual ~CInternalDriveWorker();
    virtual int execute() __asm__("FUN_083d0070");

private:
    int openDevice() __asm__("FUN_083cfe08");
    void closeDevice() __asm__("FUN_083cfd44");

    void *m_owner;
    CIODevice m_device;
    CDriveLoaderInfo m_info;
    unsigned m_waitStatus;
    unsigned m_timeout;
};

#endif
