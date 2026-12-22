/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN14CCOMConnectionC1Ev=0x08c77664 _ZN14CCOMConnectionC1EP10CCOMServeri=0x08c7761c _ZN14CSocketAddressC1EiiPKc=0x086fbc14 _ZN14CSocketAddressD1Ev=0x086fbc68 */
#include "CCOMReceiver.h"
#include "CHBSocket.h"

int CCOMServer::listen()
{
    int result = 1;
    if (!m_listener) {
        result = 0;
        m_listener = new CCOMConnection;
        if (m_listener) {
            if (m_listener->isOpen()) {
                hbSetSocketBlocking(m_listener->m_socket, m_blocking);
                CSocketAddress address(2, m_port, 0);
                result = hbBind(m_listener->m_socket, address);
                if (result)
                    result = hbListen(m_listener->m_socket, 1);
            } else {
                delete m_listener;
                m_listener = 0;
            }
        }
    }
    return result;
}

CCOMConnection *CCOMServer::accept(int timeout)
{
    CCOMConnection *connection = 0;
    if (m_listener) {
        if (timeout < 0) {
            if (hbListen(m_listener->m_socket, 1) && hbWaitConnection(m_listener->m_socket, 0) > 0) {
                int socket = hbAccept(m_listener->m_socket);
                if (socket != -1) {
                    connection = new CCOMConnection(this, socket);
                    m_connections.append(connection);
                }
            }
        } else if (timeout > 0) {
            if (hbListen(m_listener->m_socket, 1) && hbWaitConnection(m_listener->m_socket, timeout) > 0) {
                int socket = hbAccept(m_listener->m_socket);
                if (socket != -1) {
                    connection = new CCOMConnection(this, socket);
                    m_connections.append(connection);
                }
            }
        } else {
            if (hbListen(m_listener->m_socket, 1)) {
                int socket = hbAccept(m_listener->m_socket);
                if (socket != -1) {
                    connection = new CCOMConnection(this, socket);
                    m_connections.append(connection);
                }
            }
        }
    }
    return connection;
}
