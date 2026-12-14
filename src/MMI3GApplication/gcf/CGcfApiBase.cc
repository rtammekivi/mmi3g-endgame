/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN11CGcfMessagenwEj=0x0807e738 _ZN15CGcfApiCallbacknwEj=0x0807e738 _ZN11CGcfMessageC1Ev=0x08f710f0 _ZN11CGcfMessageC1EP9GCFStruct=0x08f7110c _ZN11CGcfMessageD1Ev=0x08f71128 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14C_0964f67c_160C2Ev=0x0808581c _ZN14C_0964f67c_160D2Ev=0x080857fc _ZN14CGcfHandlerMapC1Ev=0x08f72148 _ZN14CGcfHandlerMapD1Ev=0x08f71f5c _ZN14CGcfPendingMapC1Ev=0x08f7252c _ZN14CGcfPendingMapD1Ev=0x08f721b4 _ZN11CGcfPendingC1Ev=0x08f71b80 _ZN11CGcfPendingC1ERKS_=0x08f71b98 _ZN15CGcfApiCallbackC1EP11CGcfApiBaseMS0_FvP11CGcfMessageiiE=0x08f71ec0 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI14CGcfQueuedCallEC1Ev=0x08f71b4c _ZN7CHBListI14CGcfQueuedCallED1Ev=0x08f71dec _ZN7CHBListI14CGcfQueuedCallEixEi=0x08f71e14 _ZN7CHBListI14CGcfQueuedCallE6appendERKS0_=0x08f728ec _ZN7CHBListI14CGcfQueuedCallE6resizeEiRKS0_=0x08f72754 _ZTV11CGcfApiBase=0x09931fcc _ZTV15CGcfApiCallback=0x09931ff8 _ZN11CGcfApiBaseC2EP8CGScpApiRK9CHBStringi=0x08f72544 _ZN11CGcfApiBaseD0Ev=0x08f721cc _ZN11CGcfApiBaseD1Ev=0x08f722dc _ZN11CGcfApiBaseD2Ev=0x08f723e4 _ZN11CGcfApiBase12processEventERK8CSGEvent=0x08f73908 _ZNK15CGcfApiCallback5cloneEv=0x08f73b58 memset=0x0804b7cc _ZN15CGcfApiCallback6invokeEP11CGcfMessageii=0x08f73b20 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGcfApiBase.h"

template <> CHBList<CHBString>::CHBList(const CHBList &other);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceGcfApiBase __asm__("d_09d76a1c");
extern const char gcfApiBaseFile[] __asm__("s_09932058");
extern const char gcfUnconfigured[] __asm__("s_09932068");
extern const char gcfInvalidStruct[] __asm__("s_09932088");
extern const char gcfInvalidState[] __asm__("s_099320c4");
extern const char gcfRegisterEvents[] __asm__("s_099320f4");
extern const char gcfEventList[] __asm__("s_09932104");
extern const char gcfSetEventDestination[] __asm__("s_09932110");
extern const char gcfDestination[] __asm__("s_09932128");

typedef void (CGcfApiBase::*CGcfOnConnectedFn)();
typedef int (CGcfApiBase::*CGcfMessageReceivedFn)(GCFStruct *gcf);
extern const CGcfOnConnectedFn gcfOnConnected __asm__("d_09932078");
extern const CGcfMessageReceivedFn gcfMessageReceived __asm__("d_09932080");

CGcfApiBase::CGcfApiBase(CGScpApi *client, const CHBString &name, int ownsClient)
    : m_client(client), m_ownsClient(ownsClient), m_state(0), m_timer(timerListener()), m_serviceName(name),
      m_name(name)
{
    if (m_client == 0)
        hbAssertFailed(54, gcfApiBaseFile);
    if (m_client != 0 && CHBString(gcfUnconfigured) != m_name) {
        CGcfApiEntry entry;
        entry.api = this;
        entry.onConnected = gcfOnConnected;
        entry.messageReceived = gcfMessageReceived;
        m_client->registerApi(entry);
    }
}

CGcfApiBase::~CGcfApiBase()
{
    if (m_client != 0) {
        if (CHBString(gcfUnconfigured) != m_name)
            m_client->unregisterApi(this);
        if (m_ownsClient == 1 && m_client != 0)
            delete m_client;
    }
    for (int i = 0; i < m_handlers.count(); i++)
        delete m_handlers.valueAt(i);
}

CGcfMessage *CGcfApiBase::createCall(const char *name)
{
    CGcfMessage *msg = 0;
    if (m_client != 0 && (msg = new CGcfMessage) != 0) {
        CHBString source = m_serviceName + CHBString(name);
        int failed = !msg->setType(1) || !msg->setDest(m_client->destination()) || !msg->setSource(source);
        if (failed) {
            delete msg;
            msg = 0;
        }
    }
    return msg;
}

CGcfMessage *CGcfApiBase::createResponse(const char *dest, int id)
{
    CGcfMessage *msg = 0;
    if (m_client != 0 && (msg = new CGcfMessage) != 0) {
        int failed = !msg->setType(3) || !msg->setDest(m_client->destination()) || !msg->setSource(CHBString(dest)) ||
                     !msg->setId(id);
        if (failed) {
            delete msg;
            msg = 0;
        }
    }
    return msg;
}

int CGcfApiBase::add(const CHBString &name, const CGcfEventHandler &handler)
{
    CHBTrace trace(&traceGcfApiBase);
    if (CHBString(gcfUnconfigured) == m_name)
        return 0;
    switch (m_state) {
    case 0:
        m_timer.start(60000, 1);
        m_state = 1;
    case 1:
        m_events.append(name);
        break;
    case 2: {
        CHBList<CHBString> events;
        events.append(name);
        registerEvents(events);
        break;
    }
    default:
        return 0;
    }
    CGcfEventHandler *copy = handler.clone();
    if (m_handlers.insert(name, copy) == 1)
        return 1;
    delete copy;
    return 0;
}

int CGcfApiBase::abort(int id)
{
    if (m_state != 2)
        return 0;
    int ok = 0;
    int i = m_pending.find(id);
    if (i != -1) {
        CGcfMessage *msg = createResponse(m_pending.valueAt(i).source.c_str(), id);
        if (msg != 0) {
            if (m_client->send(msg->gcf(), 0) == 1)
                ok = 1;
            delete msg;
        }
    }
    return ok;
}

int CGcfApiBase::messageReceived(GCFStruct *gcf)
{
    CHBTrace trace(&traceGcfApiBase);
    CGcfMessage msg(gcf);
    if (!msg.isValid()) {
        trace.warning(gcfInvalidStruct);
        return 1;
    }
    switch (msg.getType(0)) {
    case 2: {
        int id = msg.getId(0);
        int i = m_pending.find(id);
        if (i != -1) {
            CGcfPending pending(m_pending.valueAt(i));
            m_pending.remove(i, i);
            pending.callback->invoke(&msg, 0, pending.cookie);
            delete pending.callback;
            return 1;
        }
        return 0;
    }
    case 4: {
        int i = m_handlers.find(msg.getName(0));
        if (i != -1)
            m_handlers.valueAt(i)->handle(&msg);
        return 0;
    }
    }
    return 1;
}

void CGcfApiBase::registerEventList(const CHBList<CHBString> &events)
{
    CGcfApiCallback callback(this, 0);
    CGcfMessage *msg = createCall(gcfRegisterEvents);
    if (msg != 0 && !msg->setStringList(gcfEventList, events)) {
        delete msg;
        msg = 0;
    }
    executeCall(msg, 0, callback);
}

void CGcfApiBase::setEventDestination()
{
    CGcfApiCallback callback(this, 0);
    CGcfMessage *msg = createCall(gcfSetEventDestination);
    if (msg != 0 && !msg->setString(gcfDestination, m_client->destination())) {
        delete msg;
        msg = 0;
    }
    executeCall(msg, 0, callback);
}

void CGcfApiBase::processEvent(const CSGEvent &event)
{
    CHBTrace trace(&traceGcfApiBase);
    if (m_timer == *event.timer) {
        m_state = 3;
        for (int i = 0; i < m_queue.count(); i++) {
            CGcfQueuedCall &call = m_queue[i];
            executeCall(call.msg, call.cookie, *call.callback);
            delete call.callback;
        }
        m_queue.resize(0, CGcfQueuedCall());
        m_events.clear();
    }
}

void CGcfApiBase::onConnected()
{
    CHBTrace trace(&traceGcfApiBase);
    m_timer.stop();
    m_state = 2;
    registerEvents(m_events);
    m_events.clear();
    for (int i = 0; i < m_queue.count(); i++) {
        CGcfQueuedCall &call = m_queue[i];
        executeCall(call.msg, call.cookie, *call.callback);
        delete call.callback;
    }
    m_queue.resize(0, CGcfQueuedCall());
    onApiConnected();
}

typedef void (*CGcfApiCallbackFn)(void *obj, CGcfMessage *msg, int status, int cookie);
struct CGcfApiCallbackPm {
    int pfn;
    int delta;
};

void CGcfApiCallback::invoke(CGcfMessage *msg, int status, int cookie)
{
    char *obj = (char *)m_obj;
    if (obj != 0 && ((CGcfApiCallbackPm *)&m_fn)->pfn != 0) {
        int pfn = ((CGcfApiCallbackPm *)&m_fn)->pfn;
        CGcfApiCallbackFn fn;
        if (pfn & 1)
            fn = *(CGcfApiCallbackFn *)(*(char **)(obj + ((CGcfApiCallbackPm *)&m_fn)->delta) + pfn - 1);
        else
            fn = (CGcfApiCallbackFn)pfn;
        fn(obj + ((CGcfApiCallbackPm *)&m_fn)->delta, msg, status, cookie);
    }
}

CGcfCallback *CGcfApiCallback::clone() const
{
    return new CGcfApiCallback(m_obj, m_fn);
}

int CGcfApiBase::executeCall(CGcfMessage *msg, int cookie, CGcfCallback &callback)
{
    CHBTrace trace(&traceGcfApiBase);
    int failed;
    CGcfMessage error;
    int id = gcfInvalidId;
    if ((failed = CHBString(gcfUnconfigured) == m_name || msg == 0 || msg->getType(0) != 1)) {
        callback.invoke(&error, 3, cookie);
    } else {
        switch (m_state) {
        case 0:
            m_timer.start(60000, 1);
            m_state = 1;
        case 1: {
            CGcfQueuedCall call;
            call.msg = msg;
            call.callback = callback.clone();
            call.cookie = cookie;
            m_queue.append(call);
            return gcfInvalidId;
        }
        case 2: {
            CGcfPending pending;
            pending.callback = callback.clone();
            pending.cookie = cookie;
            pending.source = msg->getSource(0);
            if (m_client->send(msg->gcf(), 0) != 1 || (id = msg->getId(0), m_pending.insert(id, pending) == 0)) {
                callback.invoke(&error, 3, cookie);
                id = gcfInvalidId;
                delete pending.callback;
            }
            break;
        }
        case 3:
            callback.invoke(&error, 2, cookie);
            break;
        default:
            trace.error(gcfInvalidState, m_state);
            break;
        }
    }
    if (msg != 0)
        delete msg;
    return id;
}
