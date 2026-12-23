/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBLoggerD1Ev=0x08df18ac _ZN25CHBMostOverIPServerSocketC1Et=0x08df5c68 _ZN25CHBMostOverIPServerSocketD1Ev=0x08df5e14 _ZN25CHBMostOverIPServerSocketD0Ev=0x08df5d88 _ZTV25CHBMostOverIPServerSocket=0x0985bda8 _ZN16CTcpServerSocketC1Eti=0x08c7727c _ZN16CTcpServerSocketD1Ev=0x08c77394 _ZN14CTcpConnectionC1Ev=0x08c77664 _ZN14CTcpConnectionD1Ev=0x08c77780 _ZN17CMoipSocketStreamC1ER14CTcpConnection=0x08c76f88 _ZN10CMoipMutexC1Eii=0x080847d8 _ZN10CMoipMutexD1Ev=0x080847ec _ZN17IMoipServerSocketD2Ev=0x08df6000 _ZN18CHBMostOverIPEventC1ERK17CMoipNetworkState=0x08df5a34 _ZN18CHBMostOverIPEventD1Ev=0x08df5820 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBMostOverIPServerSocket.h"
#include "CHBMostOverIPEvent.h"

extern const char s_component[] __asm__("s_0985bdc8");
extern const char s_listenFailed[] __asm__("s_0985bdd0");
extern const char s_connected[] __asm__("s_0985be6c");

enum { LOG_CONSOLE = 's' };

CHBMostOverIPServerSocket::CHBMostOverIPServerSocket(unsigned short port)
    : m_server(port, 1), m_stream(new CMoipSocketStream(m_unconnected)), m_connection(0), m_mutex(1, 0),
      m_log(s_component, LOG_CONSOLE)
{
}

CHBMostOverIPServerSocket::~CHBMostOverIPServerSocket()
{
    disconnect(0);
    delete m_stream;
    m_stream = 0;
    m_server.close();
}

void CHBMostOverIPServerSocket::disconnect(int isLocking)
{
    if (isLocking)
        m_mutex.lock();
    m_server.remove(m_connection);
    delete m_connection;
    m_connection = 0;
    if (isLocking)
        m_mutex.unlock();
}

int CHBMostOverIPServerSocket::connect()
{
    if (!m_server.listen()) {
        m_log.warning(1, s_listenFailed, 87);
        return 0;
    }
    if (m_server.isConnected())
        return 1;
    CMoipMutexLock lock(m_mutex);
    if (!m_server.isConnected()) {
        CTcpConnection *connection = m_server.accept(0);
        if (connection) {
            delete m_stream;
            m_stream = new CMoipSocketStream(*connection);
            disconnect(1);
            m_connection = connection;
            m_log.info(2, s_connected, port());
            CMoipNetworkState state;
            state.status = MOIP_NET_ON;
            CHBMostOverIPEvent event(state);
            event.send();
        } else {
            delete m_stream;
            m_stream = new CMoipSocketStream(m_unconnected);
            disconnect(1);
        }
    }
    return m_server.isConnected();
}
