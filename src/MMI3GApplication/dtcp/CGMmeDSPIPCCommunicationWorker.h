#ifndef CGMMEDSPIPCCOMMUNICATIONWORKER_H
#define CGMMEDSPIPCCOMMUNICATIONWORKER_H

#pragma interface

#include "CGMmeDSPCommunicationIPC.h"
#include "CGMmeDSPMessage.h"

struct CDSPWorkerState {
    CDSPWorkerState(int isRunning);
    ~CDSPWorkerState();

    int m_isRunning;
};

class CDSPWorkerStateEvent {
public:
    static CDSPWorkerStateEvent *create(const CDSPWorkerState &state) __asm__("FUN_08fe98ac");
    virtual ~CDSPWorkerStateEvent();
    virtual void vf2();
    virtual void post();
};

class CDSPMessageEvent {
public:
    static CDSPMessageEvent *create(const CGMmeDSPMessage &message) __asm__("FUN_08fe9a7c");
    virtual ~CDSPMessageEvent();
    virtual void vf2();
    virtual void post();
};

class CHBWorker {
public:
    CHBWorker();
    virtual ~CHBWorker();
    virtual int execute() = 0;

private:
    char m_4[40];
};

class CGMmeDSPIPCCommunicationWorker : public CHBWorker {
public:
    CGMmeDSPIPCCommunicationWorker(const char *channel);
    virtual ~CGMmeDSPIPCCommunicationWorker();
    virtual int execute() __asm__("FUN_08fe9ab4");

private:
    const char *m_channel;
    CGMmeDSPCommunicationIPC m_ipc;
};

#endif
