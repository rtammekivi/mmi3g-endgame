/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CASWDLCheckedSocketStream.h"
#include "CCOMReceiver.h"
#include "CHBSocket.h"

int CHBSocketStream::isConnected()
{
    return m_connection->m_socket != -1;
}

int CHBSocketStream::write(const void *data, int size)
{
    int result = 0;
    if (isConnected())
        result = hbSend(m_connection->m_socket, data, size);
    return result;
}

int CHBSocketStream::read(void *buffer, int size)
{
    int result = 0;
    if (isConnected())
        result = hbReceive(m_connection->m_socket, buffer, size);
    return result;
}
