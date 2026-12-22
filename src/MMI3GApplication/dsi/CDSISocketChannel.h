#ifndef CDSISOCKETCHANNEL_H
#define CDSISOCKETCHANNEL_H

#include "CDSIStreamQueue.h"

#pragma interface

class CDSISocketChannelIOStream : public CHBIOStream {
public:
    CDSISocketChannelIOStream(int socket);
    virtual ~CDSISocketChannelIOStream();
    virtual int read(void *data, int size) __asm__("FUN_08703208");
    virtual int write(const void *data, unsigned size) __asm__("FUN_08703284");

private:
    int m_socket;
};

class CDSISocketChannelConnection {
public:
    CDSISocketChannelConnection(int socket, CDSIStreamQueue *queue, int sender, int address, int port);
    CDSIStream *receiveStream() __asm__("FUN_08701b50");
    bool sendStream(CDSIStream *stream) __asm__("FUN_08701c58");
    unsigned socket() const { return m_socket; }

private:
    int m_sender;
    int m_sending;
    int m_receiving;
    CDSIStreamQueue *m_queue;
    int m_socket;
    CDSIStream *m_stream;
    int m_address;
    int m_port;
};

class CDSISocketChannelThread : public CDSIThread {
public:
    int execute() __asm__("FUN_08701874");

private:
    CDSIStreamQueue *m_queue;
    unsigned m_timeout;
    int m_started;
};

#endif
