/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 _ZN23CGResourcePrioManagerLCD1Ev=0x08388090 _ZN23CGResourcePrioManagerLCD0Ev=0x08387f7c _ZTV23CGResourcePrioManagerLC=0x094e44d4 _ZN7RpmBaseD2Ev=0x080b43a4 _ZN12RpmTimerBaseD2Ev=0x080857fc _ZN8CHBTimerD1Ev=0x08094ab4 _ZdlPv=0x0807e414 _ZN8CHBTimerC1EP12RpmTimerBase=0x08094968 _ZN10RpmByteBufC1Ev=0x0807dd08 _ZN10RpmByteBufD1Ev=0x0807d524 */
#pragma interface
#include "CHBTrace.h"
struct RpmNode {
    RpmNode *next;
    RpmNode *prev;
    unsigned channel;
    unsigned handle;
    unsigned m_16;
    unsigned long long m_20;
    unsigned long long m_28;
    int m_36;
    unsigned char m_40[6];
    char m_46[2];
    void init() { next = prev = this; }
    bool empty() const { return this == next; }
    void unlink() { prev->next = next; next->prev = prev; }
};

int rpmCheckNode(const char *name, RpmNode *n) __asm__("FUN_083876e8");
void traceErrorf(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079a2c");
extern const char msg0[] __asm__("s_094e4698");
extern const char msg1[] __asm__("s_094e46a4");
extern const char msg2[] __asm__("s_094e46b4");
extern const char msg3[] __asm__("s_094e46c4");
extern const char msg4[] __asm__("s_094e46d8");
void *operator new(unsigned n) throw() __asm__("FUN_0807e738");

unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");
class RpmTimerBase;
struct CHBTimer {
    CHBTimer(RpmTimerBase *listener);
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(unsigned ms, int once) __asm__("FUN_08094afc");
    char m_0[16];
};
int hbTimerEquals(CHBTimer *a, CHBTimer *b) __asm__("FUN_080949b0");
extern const CHBTraceInfo traceRpmLC __asm__("d_09cd95f0");
extern const char msgReqTimeout[] __asm__("s_094e46ec");
extern const char msgReqIgnored[] __asm__("s_094e4728");
extern const char msgRetryTimeout[] __asm__("s_094e4764");
extern const char msgRqC[] __asm__("s_094e479c");
extern const char msgRqNxt[] __asm__("s_094e47b8");
extern const char msgActC[] __asm__("s_094e47d8");
extern const char msgDealloc[] __asm__("s_094e488c");
extern const CHBTraceInfo traceRpmLCReq __asm__("d_09cd9608");
extern const char msgReRequestFailed[] __asm__("s_094e4eac");
extern const CHBTraceInfo traceRpmLCResult __asm__("d_09cd95fc");
extern const char msgNoSinks[] __asm__("s_094e4920");
extern const char msgReqResult[] __asm__("s_094e4958");
extern const char msgActiveChannels[] __asm__("s_094e4990");
extern const char msgRelResult[] __asm__("s_094e49a0");
extern const char msgRelUnknown[] __asm__("s_094e49d4");
extern const char msgRelNotConnected[] __asm__("s_094e4fd4");
extern const char msgRelNoHandle[] __asm__("s_094e5008");
extern const char msgRelChannel[] __asm__("s_094e504c");
extern const char msgRelBadState[] __asm__("s_094e507c");
extern const char msgRelSendFailed[] __asm__("s_094e50d8");
extern const char msgActiveChannels2[] __asm__("s_094e5100");
extern const char msgRelAll[] __asm__("s_094e5110");
extern const char msgRelAllNotConnected[] __asm__("s_094e512c");
extern const char msgRelAllFailed[] __asm__("s_094e5164");
extern const char msgReqChannel[] __asm__("s_094e4edc");
extern const char msgReqNotConnected[] __asm__("s_094e4f04");
extern const char msgReqBadState[] __asm__("s_094e4f38");
extern const char msgReqSendFailed[] __asm__("s_094e4f90");
extern const char msgRequestedChannels[] __asm__("s_094e4fc0");
extern const char msgFreeInconsistent[] __asm__("s_094e4578");
extern const char msgListCount[] __asm__("s_094e45a8");
extern const char msgListName[] __asm__("s_094e45c0");
extern const char msgNextSelf[] __asm__("s_094e45cc");
extern const char msgPrevSelf[] __asm__("s_094e4600");
extern const char msgUnknownState[] __asm__("s_094e4634");
extern const char msgChannelState[] __asm__("s_094e4640");
extern const char *const rpmStateNames[] __asm__("d_09a37704");
extern const char msgTimerStopped[] __asm__("s_094e481c");
extern const char msgTimerStarted[] __asm__("s_094e483c");
extern const char msgInit[] __asm__("s_094e48bc");
extern const char msgSendRequest[] __asm__("s_094e4e68");
extern const char msgActNxt[] __asm__("s_094e47f8");

extern const char msgJobWrongApp[] __asm__("s_094e4a04");
extern const char msgJobUnknown[] __asm__("s_094e4a3c");
extern const char msgJobNoListener[] __asm__("s_094e4a7c");
extern const char msgJob0[] __asm__("s_094e4aa0");
extern const char msgJob1[] __asm__("s_094e4ae0");
extern const char msgJob2[] __asm__("s_094e4b1c");
extern const char msgJob5[] __asm__("s_094e4b60");
extern const char msgJob3[] __asm__("s_094e4ba0");
extern const char msgJob4[] __asm__("s_094e4bdc");
extern const char msgJob6[] __asm__("s_094e4c18");
extern const char msgJob7[] __asm__("s_094e4c5c");
extern const char msgJobDefault[] __asm__("s_094e4ca0");
extern const char nameD80[] __asm__("s_094e4cec");
extern const char nameD81[] __asm__("s_094e4cfc");
extern const char nameD82[] __asm__("s_094e4d0c");
extern const char nameD83[] __asm__("s_094e4d20");
extern const char nameD84[] __asm__("s_094e4d34");
extern const char nameOther[] __asm__("s_094e4d4c");
extern const char kindA[] __asm__("s_094e4d58");
extern const char kindB[] __asm__("s_094e4d64");
extern const char kindC[] __asm__("s_094e4d74");
extern const char kindD[] __asm__("s_094e4d84");
extern const char kindE[] __asm__("s_094e4d8c");
extern const char kindF[] __asm__("s_094e4d94");
extern const char kindOther[] __asm__("s_094e4d9c");
extern const char msgHandle[] __asm__("s_094e4da8");
extern const char msgConnectFailed[] __asm__("s_094e4dc0");
extern const char msgProxyWarning[] __asm__("s_094e4df8");
struct RpmAttr;
int rpmProxyAttach(char *m) __asm__("FUN_08c5d65c");
int rpmProxyDetach(char *m) __asm__("FUN_08c5d4d0");
unsigned rpmAttrU16(RpmAttr *a) __asm__("FUN_0809d2a8");
unsigned rpmAttrState(RpmAttr *a) __asm__("FUN_0809d03c");
struct RpmEvent {
    char m_0[20];
    int kind;
    short m_24;
    unsigned short id;
};

class RpmListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void jobGranted(unsigned channel);
    virtual void jobSuspended(unsigned channel);
    virtual void jobReleased(unsigned channel);
    virtual void requestTimeout(unsigned channel);
    virtual void requestFailed(unsigned channel);
    virtual void jobBlocked(unsigned channel);
};

void staticInitRpm(int initialize, int priority) __asm__("FUN_083884b4");
void staticFiniRpm() __asm__("FUN_08388534");

struct RpmEvent;
struct RpmTimerEvent {
    char m_0[20];
    CHBTimer *timer;
};

class RpmBase {
public:
    virtual ~RpmBase();
    virtual void handle(RpmEvent *e);
    int m_4;
    int m_8;
    int m_12;
};

class RpmTimerBase {
public:
    virtual ~RpmTimerBase();
    virtual void onTimer(RpmTimerEvent *e);
    char m_4[12];
};

class RpmStreamBase {
public:
    virtual void v0();
};

class RpmOutStream {
public:
    virtual void v0();
    void put(const unsigned char &c) __asm__("FUN_0805e97e");
};

class RpmByteBuf : public RpmStreamBase, public RpmOutStream {
public:
    RpmByteBuf();
    ~RpmByteBuf();

    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

int rpmRequestSetAppId(char *m, unsigned short id) __asm__("FUN_08388c34");
int rpmRequestSetType(char *m, unsigned short type) __asm__("FUN_08388ce4");
int rpmRequestSetAddress(char *m, const RpmByteBuf &b) __asm__("FUN_08388d3c");
int rpmRequestSetWait(char *m, int wait) __asm__("FUN_08388c8c");
int rpmRequestPrepare(char *m) __asm__("FUN_08388d94");

struct RpmAttr;
struct RpmMsg;
class CGResourcePrioManagerLC;
void *rpmProxyCreate(int a, CGResourcePrioManagerLC *owner, int b) __asm__("FUN_0838826c");
void rpmProxyConnect(void *proxy) __asm__("FUN_08c6e434");
void rpmProxySetClient(void *proxy, CGResourcePrioManagerLC *owner) __asm__("FUN_08c6f1bc");
char *rpmProxyRequestMsg(void *proxy) __asm__("FUN_0853ebb8");
char *rpmProxyReleaseMsg(void *proxy) __asm__("FUN_0853ebca");
char *rpmProxyJobStateMsg(void *proxy) __asm__("FUN_0853ebde");
RpmMsg *rpmReleaseAllMsg(void *proxy) __asm__("FUN_0853ebf2");
int rpmMsgSetAppId(RpmMsg *m, unsigned short id) __asm__("FUN_08388eb4");
int rpmReleaseAllPrepare(RpmMsg *m) __asm__("FUN_0853e7b0");
int rpmSend(void *m) __asm__("FUN_08c6d43a");
int rpmReleaseSetHandle(char *m, unsigned handle) __asm__("FUN_08388dcc");
int rpmReleaseSetFlag(char *m, int flag) __asm__("FUN_08388e24");
int rpmReleasePrepare(char *m) __asm__("FUN_08388e7c");
unsigned rpmAttrValue(RpmAttr *a) __asm__("FUN_0809d514");

class CGResourcePrioManagerLC : public RpmBase, public RpmTimerBase {
public:
    virtual ~CGResourcePrioManagerLC();
    virtual void handle(RpmEvent *e) __asm__("FUN_083889ac");
    void freeChannel(RpmNode *n) __asm__("FUN_0838795c");
    RpmNode *findByHandle(unsigned handle) __asm__("FUN_083879b0");
    RpmNode *getChannel(unsigned channel) __asm__("FUN_083879f0");

    void startRequestTimer(RpmNode *n) __asm__("FUN_08387eb8");
    void startRetryTimer(RpmNode *n) __asm__("FUN_08387f10");
    void expireChannelTimers() __asm__("FUN_08387c00");
    void checkTimers(RpmNode *n, unsigned long long now) __asm__("FUN_08387ac0");
    void retryRequest(RpmNode *n) __asm__("FUN_08389054");
    void dumpList(const char *name, RpmNode *list) __asm__("FUN_08387758");
    void requestResourceResult() __asm__("FUN_083885a0");
    void releaseResource(unsigned channel) __asm__("FUN_0838927c");
    void requestResource(unsigned channel, unsigned char a, unsigned char b, unsigned char c, unsigned char d,
                         unsigned char e, unsigned char f) __asm__("FUN_08389100");
    void releaseAllResources() __asm__("FUN_083893c4");
    void releaseResourceResult() __asm__("FUN_0838864c");
    int sendRequest(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned char e,
                    unsigned char f) __asm__("FUN_08388f0c");
    void init(RpmListener *listener) __asm__("FUN_08388378");
    void restartTimer() __asm__("FUN_08387cc8");
    void jobStateStatus() __asm__("FUN_083886ec");
    virtual void onTimer(RpmTimerEvent *e) __asm__("FUN_0838855c");

private:
    short m_32;
    char m_34[2];
    void *m_proxy;
    char *m_reqResult;
    char *m_relResult;
    char *m_jobState;
    int m_connected;
    unsigned short m_appId;
    char m_58[2];
    RpmListener *m_listener;
    RpmNode m_rq;
    RpmNode m_active;
    RpmNode m_free;
    int m_maxRetries;
    unsigned m_retryMs;
    unsigned m_requestMs;
    CHBTimer *m_timer;
};

void CGResourcePrioManagerLC::freeChannel(RpmNode *n)
{
    n->m_28 = 0;
    n->m_20 = 0;
    n->m_16 = 0;
    n->handle = 0;
    n->m_36 = 0;
    rpmCheckNode(msg0, n);
    RpmNode *f = m_free.next;
    n->unlink();
    RpmNode *p = f->prev;
    p->next = n;
    n->prev = p;
    n->next = f;
    f->prev = n;
}

RpmNode *CGResourcePrioManagerLC::findByHandle(unsigned handle)
{
    for (RpmNode *n = m_active.next; n != &m_active; n = n->next)
        if (n->handle == handle) {
            rpmCheckNode(msg1, n);
            return n;
        }
    return 0;
}

RpmNode *CGResourcePrioManagerLC::getChannel(unsigned channel)
{
    RpmNode *n;
    for (n = m_rq.next; n != &m_rq; n = n->next)
        if (n->channel == channel) {
            rpmCheckNode(msg2, n);
            return n;
        }
    for (n = m_active.next; n != &m_active; n = n->next)
        if (n->channel == channel) {
            rpmCheckNode(msg3, n);
            return n;
        }
    for (n = m_free.next; n != &m_free; n = n->next)
        if (n->channel == channel) {
            rpmCheckNode(msg4, n);
            n->unlink();
            return n;
        }
    n = (RpmNode *)operator new(48);
    n->m_16 = 0;
    n->handle = 0;
    n->m_36 = 0;
    n->channel = channel;
    n->m_20 = 0;
    n->m_28 = 0;
    n->next = n;
    n->prev = n;
    return n;
}

void CGResourcePrioManagerLC::startRequestTimer(RpmNode *n)
{
    n->m_28 = hbClockTime(0);
    n->m_28 += (unsigned long long)m_requestMs * 1000000;
    restartTimer();
}

void CGResourcePrioManagerLC::startRetryTimer(RpmNode *n)
{
    n->m_20 = hbClockTime(0);
    n->m_20 += (unsigned long long)m_retryMs * 1000000;
    n->m_28 = 0;
    restartTimer();
}

void CGResourcePrioManagerLC::onTimer(RpmTimerEvent *e)
{
    if (hbTimerEquals(m_timer, e->timer)) {
        expireChannelTimers();
        restartTimer();
    }
}

void staticFiniRpm()
{
    staticInitRpm(0, 65535);
}

void CGResourcePrioManagerLC::expireChannelTimers()
{
    CHBTrace t(&traceRpmLC);
    unsigned long long now = hbClockTime(0);
    RpmNode *n, *nx;
    for (n = m_rq.next, nx = n->next; n != &m_rq; n = nx, nx = n->next) {
        checkTimers(n, now);
        rpmCheckNode(msgRqC, n);
        rpmCheckNode(msgRqNxt, nx);
    }
    for (n = m_active.next, nx = n->next; n != &m_active; n = nx, nx = n->next) {
        checkTimers(n, now);
        rpmCheckNode(msgActC, n);
        rpmCheckNode(msgActNxt, nx);
    }
}

CGResourcePrioManagerLC::~CGResourcePrioManagerLC()
{
    CHBTrace t(&traceRpmLC);
    t.info(msgDealloc);
    delete m_timer;
    {
        RpmNode *h = &m_rq;
        while (h != h->next) {
            RpmNode *n = m_rq.next;
            n->unlink();
            delete n;
        }
    }
    {
        RpmNode *h = &m_active;
        while (h != h->next) {
            RpmNode *n = m_active.next;
            n->unlink();
            delete n;
        }
    }
    while (!m_free.empty()) {
        RpmNode *n = m_free.next;
        n->unlink();
        delete n;
    }
}

void CGResourcePrioManagerLC::retryRequest(RpmNode *n)
{
    if (n->m_36 && n->m_16 == 1) {
        if (!sendRequest(n->m_40[0], n->m_40[1], n->m_40[2], n->m_40[3], n->m_40[4], n->m_40[5])) {
            CHBTrace t(&traceRpmLCReq);
            t.error(msgReRequestFailed);
            freeChannel(n);
            m_listener->requestFailed(n->channel);
        }
    }
}

void CGResourcePrioManagerLC::requestResourceResult()
{
    CHBTrace t(&traceRpmLCResult);
    RpmNode *h = &m_rq;
    if (h == h->next) {
        t.error(msgNoSinks);
    } else {
        RpmNode *n = m_rq.next;
        n->unlink();
        n->handle = rpmAttrValue((RpmAttr *)(m_reqResult + 0x1c4));
        RpmNode *f = m_active.next;
        RpmNode *p = f->prev;
        p->next = n;
        n->prev = p;
        n->next = f;
        f->prev = n;
        t.info(msgReqResult, n->handle, n->channel);
        dumpList(msgActiveChannels, &m_active);
    }
}

void CGResourcePrioManagerLC::releaseResourceResult()
{
    CHBTrace t(&traceRpmLCResult);
    RpmNode *n = findByHandle(rpmAttrValue((RpmAttr *)(m_relResult + 0x1c4)));
    if (n) {
        t.info(msgRelResult, n->handle, n->channel);
        dumpList(msgActiveChannels, &m_active);
    } else {
        t.warning(msgRelUnknown, rpmAttrValue((RpmAttr *)(m_relResult + 0x1c4)));
    }
}

void CGResourcePrioManagerLC::releaseResource(unsigned channel)
{
    CHBTrace t(&traceRpmLCReq);
    if (!m_connected) {
        t.warning(msgRelNotConnected);
        return;
    }
    RpmNode *n = getChannel(channel);
    if (n->handle == 0) {
        t.error(msgRelNoHandle, n->channel, n->handle);
        freeChannel(n);
        return;
    }
    t.info(msgRelChannel, n->channel, n->handle);
    if (n->m_16 != 3)
        t.error(msgRelBadState, n->channel, n->handle, n->m_16);
    rpmReleaseSetHandle(m_relResult, n->handle);
    rpmReleaseSetFlag(m_relResult, 0);
    rpmReleasePrepare(m_relResult);
    if (!rpmSend(m_relResult)) {
        t.error(msgRelSendFailed);
        return;
    }
    n->unlink();
    n->m_16 = 2;
    RpmNode *f = m_active.next;
    RpmNode *p = f->prev;
    p->next = n;
    n->prev = p;
    n->next = f;
    f->prev = n;
    startRetryTimer(n);
    dumpList(msgActiveChannels2, &m_active);
}

void CGResourcePrioManagerLC::releaseAllResources()
{
    CHBTrace t(&traceRpmLCReq);
    t.info(msgRelAll);
    {
        RpmNode *h = &m_rq;
        while (h != h->next)
            freeChannel(m_rq.next);
    }
    {
        RpmNode *h = &m_active;
        while (h != h->next)
            freeChannel(m_active.next);
    }
    if (!m_connected) {
        t.warning(msgRelAllNotConnected);
        return;
    }
    RpmMsg *m = rpmReleaseAllMsg(m_proxy);
    rpmMsgSetAppId(m, m_appId);
    rpmReleaseAllPrepare(m);
    if (!rpmSend(m))
        t.error(msgRelAllFailed);
}

void CGResourcePrioManagerLC::requestResource(unsigned channel, unsigned char a, unsigned char b, unsigned char c,
                                              unsigned char d, unsigned char e, unsigned char f)
{
    CHBTrace t(&traceRpmLCReq);
    t.info(msgReqChannel, channel);
    if (!m_connected) {
        t.warning(msgReqNotConnected);
        return;
    }
    RpmNode *n = getChannel(channel);
    if (n->m_16) {
        t.error(msgReqBadState, n->channel, n->handle, n->m_16);
        freeChannel(n);
    }
    n->unlink();
    if (!sendRequest(a, b, c, d, e, f)) {
        t.error(msgReqSendFailed);
        freeChannel(n);
        if (m_listener)
            m_listener->requestFailed(n->channel);
        return;
    }
    n->m_16 = 1;
    n->m_36 = 0;
    n->m_40[0] = a;
    n->m_40[1] = b;
    n->m_40[2] = c;
    n->m_40[3] = d;
    n->m_40[4] = e;
    n->m_40[5] = f;
    RpmNode *h = &m_rq;
    RpmNode *p = h->prev;
    p->next = n;
    n->prev = p;
    n->next = h;
    h->prev = n;
    dumpList(msgRequestedChannels, &m_rq);
    startRetryTimer(n);
}

void CGResourcePrioManagerLC::dumpList(const char *name, RpmNode *list)
{
    CHBTrace t(&traceRpmLC);
    if (!t.isEnabled(66))
        return;
    int count = 0;
    for (RpmNode *c = m_free.next; c != &m_free; c = c->next, count++) {
        if (c->next == c || c->prev == c) {
            count = -1;
            if (t.isEnabled(2))
                traceErrorf(&t, msgFreeInconsistent, name, c->channel);
            break;
        }
        if (!rpmCheckNode(name, c))
            break;
    }
    if (count) {
        if (t.isEnabled(64))
            t.debug(msgListCount, name, count);
    } else {
        if (t.isEnabled(64))
            t.debug(msgListName, name);
    }
    if (list) {
        for (RpmNode *c = list->next; c != list; c = c->next) {
            if (c->next == c) {
                if (t.isEnabled(2))
                    traceErrorf(&t, msgNextSelf, name, c->channel);
                break;
            }
            if (c->prev == c) {
                if (t.isEnabled(2))
                    traceErrorf(&t, msgPrevSelf, name, c->channel);
                break;
            }
            if (!rpmCheckNode(name, c))
                break;
            if (t.isEnabled(64))
                t.debug(msgChannelState, c->channel, c->handle, c->m_16,
                        c->m_16 > 3 ? msgUnknownState : rpmStateNames[c->m_16], c->m_36,
                        (unsigned)(c->m_20 / 1000000), c->m_40[0], c->m_40[1], c->m_40[2], c->m_40[3], c->m_40[4],
                        c->m_40[5]);
        }
    }
}

void CGResourcePrioManagerLC::restartTimer()
{
    CHBTrace t(&traceRpmLC);
    unsigned long long next = 0;
    RpmNode *which = 0;
    RpmNode *c;
    for (c = m_rq.next; c != &m_rq; c = c->next) {
        unsigned long long old = next;
        if (c->m_28 && (!next || c->m_28 < next))
            next = c->m_28;
        if (c->m_20 && (!next || c->m_20 < next))
            next = c->m_20;
        if (old != next)
            which = c;
    }
    for (c = m_active.next; c != &m_active; c = c->next) {
        unsigned long long old = next;
        if (c->m_28 && (!next || c->m_28 < next))
            next = c->m_28;
        if (c->m_20 && (!next || c->m_20 < next))
            next = c->m_20;
        if (old != next)
            which = c;
    }
    if (!next) {
        t.info(msgTimerStopped);
        m_timer->stop();
    } else {
        unsigned long long now = hbClockTime(0);
        t.info(msgTimerStarted, (unsigned)(now / 1000000), which->channel, which->handle,
               next > now ? (unsigned)((next - now) / 1000000) : 1);
        if (next > now)
            m_timer->start((unsigned)((next - now) / 1000000), 1);
        else
            m_timer->start(1, 1);
    }
}

void CGResourcePrioManagerLC::init(RpmListener *listener)
{
    CHBTrace t(&traceRpmLC);
    t.info(msgInit);
    m_appId = 0xffff;
    m_32 = 1;
    m_listener = listener;
    m_connected = 0;
    m_timer = new CHBTimer(this);
    m_maxRetries = 3;
    m_requestMs = 200;
    m_retryMs = 15000;
    m_proxy = rpmProxyCreate(1, this, 0);
    rpmProxyConnect(m_proxy);
    rpmProxySetClient(m_proxy, this);
    m_reqResult = rpmProxyRequestMsg(m_proxy);
    m_relResult = rpmProxyReleaseMsg(m_proxy);
    m_jobState = rpmProxyJobStateMsg(m_proxy);
    m_rq.next = m_rq.prev = &m_rq;
    m_active.next = m_active.prev = &m_active;
    m_free.next = m_free.prev = &m_free;
}

int CGResourcePrioManagerLC::sendRequest(unsigned char a, unsigned char b, unsigned char c, unsigned char d,
                                         unsigned char e, unsigned char f)
{
    CHBTrace t(&traceRpmLCReq);
    t.info(msgSendRequest, (unsigned short)m_32, a, b, c, d, e, f);
    rpmRequestSetAppId(m_reqResult, m_appId);
    rpmRequestSetType(m_reqResult, m_32);
    RpmByteBuf buf;
    buf.put(a);
    buf.put(b);
    buf.put(c);
    buf.put(d);
    buf.put(e);
    buf.put(f);
    rpmRequestSetAddress(m_reqResult, buf);
    rpmRequestSetWait(m_reqResult, 1);
    rpmRequestPrepare(m_reqResult);
    return rpmSend(m_reqResult);
}

extern const char msgInconsistent[] __asm__("s_094e4520");

int rpmCheckNode(const char *name, RpmNode *n)
{
    if (n->prev->next == n && n->next->prev == n)
        return 1;
    CHBTrace t(&traceRpmLC);
    if (t.isEnabled(2))
        traceErrorf(&t, msgInconsistent, name, n->channel);
    return 0;
}

void CGResourcePrioManagerLC::checkTimers(RpmNode *n, unsigned long long now)
{
    if (n->m_20 && n->m_20 <= now) {
        CHBTrace t(&traceRpmLC);
        t.warning(msgReqTimeout, n->channel, n->handle, (unsigned)((now - n->m_20) / 1000000));
        n->m_20 = 0;
        if (m_listener)
            m_listener->requestTimeout(n->channel);
        else
            t.error(msgReqIgnored, n->channel, n->handle);
    } else if (n->m_28 && n->m_28 <= now) {
        CHBTrace t(&traceRpmLC);
        t.warning(msgRetryTimeout, n->channel, n->handle, (unsigned)((now - n->m_28) / 1000000));
        n->m_28 = 0;
        retryRequest(n);
    }
}

void CGResourcePrioManagerLC::handle(RpmEvent *const e)
{
    CHBTrace t(&traceRpmLCResult);
    if (t.isEnabled(64)) {
        const char *name;
        const char *kind;
        switch (e->id) {
        case 0xd80: name = nameD80; break;
        case 0xd81: name = nameD81; break;
        case 0xd82: name = nameD82; break;
        case 0xd84: name = nameD83; break;
        case 0xd85: name = nameD84; break;
        default: name = nameOther; break;
        }
        switch (e->kind) {
        case 11: kind = kindA; break;
        case 12: kind = kindB; break;
        case 13: kind = kindC; break;
        case 7: kind = kindD; break;
        case 1: kind = kindE; break;
        case 4: kind = kindF; break;
        default: kind = kindOther; break;
        }
        t.debug(msgHandle, name, kind);
    }
    switch (e->kind) {
    case 11:
        if (rpmProxyAttach(rpmProxyJobStateMsg(m_proxy)))
            m_connected = 1;
        else
            t.error(msgConnectFailed);
        break;
    case 12:
        m_connected = 0;
        rpmProxyDetach(rpmProxyJobStateMsg(m_proxy));
        break;
    case 13:
        t.warning(msgProxyWarning);
        break;
    case 1:
    case 4:
    case 7:
        switch (e->id) {
        case 0xd80: requestResourceResult(); break;
        case 0xd81: releaseResourceResult(); break;
        case 0xd82: jobStateStatus(); break;
        }
        break;
    }
}

void CGResourcePrioManagerLC::jobStateStatus()
{
    CHBTrace t(&traceRpmLCResult);
    if (m_appId != (unsigned short)rpmAttrU16((RpmAttr *)(m_jobState + 0x1c0))) {
        t.warning(msgJobWrongApp);
        return;
    }
    unsigned handle = rpmAttrValue((RpmAttr *)(m_jobState + 0x1d8));
    RpmNode *n = findByHandle(handle);
    if (!n) {
        t.warning(msgJobUnknown, handle);
        return;
    }
    if (!m_listener) {
        t.error(msgJobNoListener);
        return;
    }
    switch (rpmAttrState((RpmAttr *)(m_jobState + 0x1a8))) {
    case 0:
        t.info(msgJob0, n->handle, n->channel);
        startRetryTimer(n);
        break;
    case 1:
        t.info(msgJob1, n->handle, n->channel);
        n->m_16 = 3;
        dumpList(msgActiveChannels, &m_active);
        n->m_28 = 0;
        n->m_20 = 0;
        m_listener->jobGranted(n->channel);
        break;
    case 2:
        t.info(msgJob2, n->handle, n->channel);
        freeChannel(n);
        dumpList(msgActiveChannels, &m_active);
        m_listener->jobReleased(n->channel);
        break;
    case 5:
        t.error(msgJob5, n->handle, n->channel);
        freeChannel(n);
        dumpList(msgActiveChannels, &m_active);
        m_listener->jobBlocked(n->channel);
        break;
    case 3:
        t.warning(msgJob3, n->handle, n->channel);
        startRetryTimer(n);
        break;
    case 4:
        t.warning(msgJob4, n->handle, n->channel);
        n->m_28 = 0;
        n->m_20 = 0;
        m_listener->jobSuspended(n->channel);
        dumpList(msgActiveChannels, &m_active);
        break;
    case 6:
        t.error(msgJob6, n->handle, n->channel);
        freeChannel(n);
        dumpList(msgActiveChannels, &m_active);
        m_listener->requestFailed(n->channel);
        break;
    case 7:
        t.error(msgJob7, n->handle, n->channel);
        if (m_requestMs && (unsigned)n->m_36 < (unsigned)m_maxRetries) {
            n->m_36++;
            startRequestTimer(n);
        } else {
            freeChannel(n);
            m_listener->requestFailed(n->channel);
        }
        break;
    default:
        t.error(msgJobDefault, n->handle, n->channel);
        freeChannel(n);
        dumpList(msgActiveChannels, &m_active);
        m_listener->requestFailed(n->channel);
        break;
    }
}
