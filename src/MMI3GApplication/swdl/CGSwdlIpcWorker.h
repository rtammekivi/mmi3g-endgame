#ifndef CGSWDLIPCWORKER_H
#define CGSWDLIPCWORKER_H

#include "CHBIpcMessage.h"
#include "CHBString.h"

#pragma interface

class CWorkerBase {
public:
    CWorkerBase();
    virtual ~CWorkerBase();
    virtual int execute();

private:
    int m_4[10];
};

class CGSwdlIpcWorker : public CWorkerBase {
public:
    CGSwdlIpcWorker(int *handle, int *available, const CHBString &channel, unsigned char headerLength);
    virtual ~CGSwdlIpcWorker();
    virtual int execute() __asm__("FUN_08fa6300");

private:
    void init() __asm__("FUN_08fa60cc");

    CHBString m_name;
    int *m_handle;
    int *m_available;
    int m_open;
    CHBIpcMessage m_message;
    unsigned char m_buffer[256];
    CHBString m_channel;
    unsigned char m_headerLength;
};

class CHBThread {
public:
    void run(CWorkerBase *worker) __asm__("FUN_08083618");
};

struct CGSwdlIpcWorkerArguments {
    int *m_handle;
    int *m_available;
    const CHBString *m_channel;
    const unsigned char *m_headerLength;
};

void runIpcWorker(const CGSwdlIpcWorkerArguments &arguments, CHBThread *thread) __asm__("FUN_08fa580c");

#endif
