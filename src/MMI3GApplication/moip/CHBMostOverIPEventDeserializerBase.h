#ifndef CHBMOSTOVERIPEVENTDESERIALIZERBASE_H
#define CHBMOSTOVERIPEVENTDESERIALIZERBASE_H

#pragma interface

#include "CHBMostOverIPEvent.h"
#include "CHBMostOverIPProtocol.h"
#include "CISMOIPSpy.h"

class CMoipWorkerThread {
public:
    CMoipWorkerThread();
    virtual ~CMoipWorkerThread();
    virtual void start();
    virtual void stop();
    virtual void w4();
    virtual void run() = 0;

private:
    int m_4[10];
};

class CHBMostOverIPEventDeserializerBase : public CMoipWorkerThread {
public:
    CHBMostOverIPEventDeserializerBase(IMoipServerSocket *socket, unsigned short port,
                                       IMoipSpyConfiguration *configuration);
    virtual ~CHBMostOverIPEventDeserializerBase();
    virtual void run();
    virtual void fatalError(int error) __asm__("FUN_08df41b0");

private:
    enum { ERROR_NO_CLIENT = -1, ERROR_SOCKET_OPEN = -2, ERROR_NO_SERVER_SOCKET = -3, ERROR_SOCKET_EVENT = -4,
           ERROR_MOST_EVENT = -5, ERROR_LOGDEV_EVENT = -6, ERROR_SEND_EVENT = -7 };
    enum { MESSAGE_TYPES = MOIP_SHUTDOWN };

    int read(unsigned char *data, unsigned size) __asm__("FUN_08df40fc");
    const char *messageTypeName(unsigned type) const __asm__("FUN_08df4264");
    void dumpStatistics() __asm__("FUN_08df42d4");
    void reset() __asm__("FUN_08df4364");
    void receive() __asm__("FUN_08df45e0");
    void onShutdownStart(int state, int length, const CMoipHeader *header, const unsigned char *data)
        __asm__("FUN_08df43f4");
    void onShutdownResult(int state, int length, const CMoipHeader *header, const unsigned char *data)
        __asm__("FUN_08df44c0");
    void onShutdown(unsigned state, int length, const CMoipHeader *header, const unsigned char *data)
        __asm__("FUN_08df4598");

    IMoipServerSocket *m_socket;
    unsigned short m_port;
    CMoipCounter m_counters[MESSAGE_TYPES];
    int m_resets;
    IMoipSpyConfiguration *m_configuration;
    CISMOIPSpy *m_spy;
};

#endif
