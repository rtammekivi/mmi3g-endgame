/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZTV14CCOMConnection=0x098062e8 _ZN14CCOMConnectionC1Ev=0x08c776b0 _ZN14CCOMConnectionC2Ev=0x08c77664 _ZN14CCOMConnectionD0Ev=0x08c77728 _ZN14CCOMConnectionD1Ev=0x08c77780 _ZN14CCOMConnectionD2Ev=0x08c777d0 */
#include "CCOMReceiver.h"
#include "CHBSocket.h"

CCOMConnection::CCOMConnection() : m_socket(-1), m_server(0)
{
    if (s_count == 0)
        hbInitSockets();
    ++s_count;
    open();
}

CCOMConnection::~CCOMConnection()
{
    if (m_server)
        m_server->remove(this);
    close();
    if (--s_count == 0)
        hbReleaseSockets();
}
