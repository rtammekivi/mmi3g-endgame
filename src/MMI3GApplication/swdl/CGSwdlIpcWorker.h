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

#endif
