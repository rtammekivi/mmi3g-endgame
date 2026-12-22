/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CSocketAddressC1EiiPKc=0x086fbc14 _ZN14CSocketAddressD1Ev=0x086fbc68 _ZN20CDSISocketConnectionC1EiP17CDSISocketChanneliPKci=0x08701abc */
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);

extern const CHBTraceInfo s_serverTrace __asm__("d_09cf5f5c");
extern const char s_creating[] __asm__("s_095d46f0");
extern const char s_initFailed[] __asm__("s_095d4714");
extern const char s_socketFailed[] __asm__("s_095d4734");
extern const char s_bindFailed[] __asm__("s_095d474c");
extern const char s_listenFailed[] __asm__("s_095d4764");
extern const char s_connection[] __asm__("s_095d4780");
extern const char s_created[] __asm__("s_095d47a4");
extern const char s_channelFile[] __asm__("s_095d4640");

class CSocketAddress {
public:
    CSocketAddress(int family, int port, const char *name);
    ~CSocketAddress();
    int m_0[3];
};

int initSockets() __asm__("FUN_08c7ae14");
int openSocket() __asm__("FUN_08c7ae34");
int bindSocket(int socket, const CSocketAddress &address) __asm__("FUN_08c7aee0");
int listenSocket(int socket, int count) __asm__("FUN_08c7af40");

class CDSISocketChannel;

class CDSISocketConnection {
public:
    CDSISocketConnection(int socket, CDSISocketChannel *channel, int isServer, const char *name, int port);
    int m_0[8];
};

struct CDSISocketConnections {
    void append(CDSISocketConnection *const &connection) __asm__("FUN_0805f580");
    void add(CDSISocketConnection *connection) { append(connection); }
    int m_0[4];
};

class CDSISocketChannel {
public:
    int createServer(const char *name, int port) __asm__("FUN_086fc010");
    int m_0[13];
    CDSISocketConnections m_connections;
};

int CDSISocketChannel::createServer(const char *name, int port)
{
    CHBTrace trace(&s_serverTrace);
    trace.info(s_creating, name, port);
    if (!initSockets()) {
        trace.error(s_initFailed);
        hbAssertFailed(119, s_channelFile);
        return 0;
    }
    CSocketAddress address(2, port, name);
    int socket = openSocket();
    if (socket == -1) {
        trace.error(s_socketFailed);
        hbAssertFailed(128, s_channelFile);
        return 0;
    }
    if (!bindSocket(socket, address)) {
        trace.error(s_bindFailed, name, port);
        hbAssertFailed(136, s_channelFile);
        return 0;
    }
    if (!listenSocket(socket, 1)) {
        trace.error(s_listenFailed, name, port);
        hbAssertFailed(144, s_channelFile);
        return 0;
    }
    CDSISocketConnection *connection = new CDSISocketConnection(socket, this, 1, name, port);
    trace.info(s_connection, connection);
    m_connections.add(connection);
    do {
        trace.info(s_created, name, port, socket);
    } while (0);
    return 1;
}
