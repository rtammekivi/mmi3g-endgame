/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CDSISocketServerC1Ei=0x086fbdd8 _ZN14CDSIMsgChannelC1EiPKc=0x086fc69c */
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
void puts(const char *text) __asm__("FUN_08048fc4");

extern const CHBTraceInfo s_channelTrace __asm__("d_09cf5d24");
extern const char s_mode[] __asm__("s_095d3234");
extern const char s_socketMode[] __asm__("d_095d3240");
extern const char s_connecting[] __asm__("s_095d3244");
extern const char s_starting[] __asm__("s_095d3264");
extern const char s_threadName[] __asm__("s_095d3274");
extern const char s_started[] __asm__("s_095d3284");
extern const char s_defaultChannel[] __asm__("s_095d3290");

class CDSIChannelBase {
public:
    int m_0[17];
};

class CDSISocketServer : public CDSIChannelBase {
public:
    CDSISocketServer(int id);
    int connect(const char *address, int port) __asm__("FUN_086fc010");
    void start(const char *name, int stackSize) __asm__("FUN_086fbe3c");
};

class CDSIMsgChannel : public CDSIChannelBase {
public:
    CDSIMsgChannel(int id, const char *file);
    int m_44[7];
};

class CDSIController {
public:
    CDSIChannelBase *createChannel() __asm__("FUN_086f96b4");
    int compareSetting(const char *name, const char *value, int fallback) __asm__("FUN_086f95f0");
    int m_0[73];
    const char *m_channelFile;
    const char *m_serverAddress;
    int m_serverPort;
};

CDSIChannelBase *CDSIController::createChannel()
{
    CHBTrace trace(&s_channelTrace);
    CDSIChannelBase *channel;
    if (!compareSetting(s_mode, s_socketMode, 0)) {
        CDSISocketServer *server = new CDSISocketServer(1);
        if (!server)
            return 0;
        puts(s_connecting);
        server->connect(m_serverAddress, m_serverPort);
        puts(s_starting);
        server->start(s_threadName, 2000);
        puts(s_started);
        channel = server;
    } else {
        trace.info(s_defaultChannel);
        CDSIMsgChannel *messages = new CDSIMsgChannel(1, m_channelFile);
        if (!messages)
            return 0;
        channel = messages;
    }
    return channel;
}
