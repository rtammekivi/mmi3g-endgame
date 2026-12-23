#ifndef CHBMOSTOVERIPEVENTSERIALIZER_H
#define CHBMOSTOVERIPEVENTSERIALIZER_H

#pragma interface

#include "CHBNetServiceWrapperEvents.h"
#include "CHBMostOverIPProtocol.h"
#include "CISMOIPSpy.h"

inline const unsigned char *messageBytes(const CHBMostOutMessage &message)
{
    return streamBytes(&message.data);
}

class CHBMostOverIPEventSerializer {
public:
    CHBMostOverIPEventSerializer(IMoipServerSocket *socket, IMoipSpyConfiguration *configuration);

    void sendNetworkStatus(int status) __asm__("FUN_08df3520");
    void sendMostMessage(const CHBMostOutMessage &message) __asm__("FUN_08df3630");
    void sendDeviceId(unsigned short deviceId) __asm__("FUN_08df38a0");
    void sendShutdown(int state) __asm__("FUN_08df3964");
    void sendAllocateSuccess(unsigned char fblockId, unsigned char instanceId, CHBMessageStream &channels)
        __asm__("FUN_08df3a18");
    void sendAllocateFailed(unsigned char fblockId, unsigned char instanceId, unsigned short error)
        __asm__("FUN_08df3b20");
    void sendDeallocateSuccess(unsigned char fblockId, unsigned char instanceId, CHBMessageStream &channels)
        __asm__("FUN_08df3bf4");
    void sendDeallocateFailed(unsigned char fblockId, unsigned char instanceId, unsigned short error)
        __asm__("FUN_08df3cf8");

private:
    void send(const void *packet, unsigned short size)
    {
        if (m_socket->stream()->write(packet, size) == size && m_spy)
            m_spy->log(size, packet, 0, 0);
    }

    IMoipServerSocket *m_socket;
    CMoipStatistics m_statistics;
    IMoipSpyConfiguration *m_configuration;
    CISMOIPSpy *m_spy;
};

#endif
