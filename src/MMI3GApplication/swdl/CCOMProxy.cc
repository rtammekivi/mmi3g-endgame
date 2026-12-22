/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN13CCOMProxyBaseC2Ev=0x086bcc84 _ZN14CCOMHandlerMapC1Ev=0x086bd01c _ZN10CCOMServerC1Ev=0x086bd9d8 _ZN19CCOMReceiverStarterC1EP10CCOMServer=0x086bda6c _ZN9CCOMProxyC1Ev=0x086bd034 _ZTV9CCOMProxy=0x095c63fc */
/* asmtree-syms: */
#include "CCOMProxy.h"
#include "CHBTrace.h"

class CCOMReceiverStarter {
public:
    CCOMReceiverStarter(CCOMServer *server);

private:
    CCOMServer *m_server;
};

enum { Reply1 = 257, Reply2 = 258, Request = 256 };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int printLine(const char *format, ...) __asm__("FUN_08048fc4");
void registerProxy(CCOMProxy *proxy) __asm__("FUN_086bcc1c");
int startReceiver(const CCOMReceiverStarter &starter, const char *name) __asm__("FUN_086bccf4");
CCOMInput &operator>>(CCOMInput &stream, int &value) __asm__("FUN_0805e9d8");
CCOMInput &readType(CCOMInput &stream, unsigned &value) __asm__("FUN_086bcbec");

extern const CHBTraceInfo s_trace __asm__("d_09ce5138");
extern const CHBString s_threadName __asm__("d_09ce5134");
extern const long s_minorVersion __asm__("d_095c6410");
extern const long s_majorVersion __asm__("d_095c6414");
extern const char s_file[] __asm__("s_095c642c");
extern const char s_message[] __asm__("s_095c643c");
extern const char s_receivedType[] __asm__("s_095c6454");
extern const char s_unknownType[] __asm__("s_095c646c");
extern const char s_preRequest[] __asm__("s_095c64a0");
extern const char s_postRequest[] __asm__("s_095c64d0");
extern const char s_unknownHandler[] __asm__("s_095c6500");

CCOMProxy::CCOMProxy() : m_server(new CCOMServer), m_thread(32767)
{
    if (!m_server)
        hbAssertFailed(42, s_file);
    registerProxy(this);
    m_thread = startReceiver(CCOMReceiverStarter(m_server), s_threadName.c_str());
}

void CCOMProxy::processEvent(CCOMMessageEvent &event)
{
    CHBTrace trace(&s_trace);
    CCOMInput &input = event.m_data.input();
    unsigned char kind = 0;
    input >> kind;
    if (kind == 4) {
        int value = 0;
        input >> value;
        return;
    }
    CHBString name;
    input >> name;
    if (trace.isEnabled(64))
        trace.debug(s_message, name.c_str());
    if (kind == 3) {
        CASWDLCheckedSocketStream message(server()->m_connection, 3);
        CCOMStream &stream = message;
        stream << name << s_majorVersion << s_minorVersion;
        message.send(0);
        return;
    }
    int index = m_handlers.find(name);
    if (index != -1) {
        CCOMHandler *handler = m_handlers.at(index);
        switch (kind) {
        case 0: {
            unsigned type;
            readType(input, type);
            trace.info(s_receivedType, type);
            switch (type) {
            case Reply1:
            case Reply2:
                handler->processReply(input);
                break;
            default:
                hbAssertFailed(140, s_file);
                printLine(s_unknownType, type);
            case Request:
                printLine(s_preRequest);
                handler->processRequest(input);
                printLine(s_postRequest);
                break;
            }
            break;
        }
        case 2:
            handler->onDisconnected();
            break;
        default:
            hbAssertFailed(155, s_file);
        }
    } else {
        hbAssertFailed(121, s_file);
        trace.error(s_unknownHandler, name.c_str());
    }
}

void CCOMProxy::removeHandler(const CHBString &name, CCOMHandler *handler)
{
    int index = m_handlers.find(name);
    if (index == -1) {
        hbAssertFailed(172, s_file);
        return;
    }
    if (m_handlers.at(index) != handler) {
        hbAssertFailed(174, s_file);
        return;
    }
    m_handlers.remove(name);
}
