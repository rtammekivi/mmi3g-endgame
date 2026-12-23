/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CHBThreadEventReceiverBaseC2Ev=0x0805b7b4 _ZN28CHBWatchdogEventReceiverBaseC2Ev=0x0805bba0 _ZN18CHBRootServiceStubD2Ev=0x0806e2fc _ZN17CInterfaceVersionC1Ess=0x0805b33e _ZN22CHBThreadEventReceiverC1EP18CHBRootServiceStub=0x0806e0d8 _ZN24CHBWatchdogEventReceiverC1EP18CHBRootServiceStub=0x0806e1d8 _ZdlPv=0x08054dcc _ZTV22CHBRootServiceStubBase=0x0807d9c0 _ZN22CHBRootServiceStubBaseC2Ev=0x0806e67c _ZN22CHBRootServiceStubBaseD2Ev=0x0806e6a8 _ZTV18CHBRootServiceStub=0x0807d7c8 _ZN18CHBRootServiceStubC1Ev=0x0806e460 _ZN18CHBRootServiceStubD1Ev=0x0806e398 _ZN18CHBRootServiceStubD0Ev=0x0806e258 _ZTV22CHBThreadEventReceiver=0x0807d804 _ZN22CHBThreadEventReceiverD1Ev=0x0806e0b4 _ZN22CHBThreadEventReceiverD0Ev=0x0806e104 _ZN26CHBThreadEventReceiverBaseD2Ev=0x0805b7d8 _ZTV25CHBComponentEventReceiver=0x0807d818 _ZN25CHBComponentEventReceiverC1EP18CHBRootServiceStub=0x0806e158 _ZN29CHBComponentEventReceiverBaseC2Ev=0x0804789c _ZN25CHBComponentEventReceiverD1Ev=0x0806e134 _ZN25CHBComponentEventReceiverD0Ev=0x0806e184 _ZN29CHBComponentEventReceiverBaseD2Ev=0x080478c0 _ZTV24CHBWatchdogEventReceiver=0x0807d82c _ZN24CHBWatchdogEventReceiverD1Ev=0x0806e1b4 _ZN24CHBWatchdogEventReceiverD0Ev=0x0806e204 _ZN28CHBWatchdogEventReceiverBaseD2Ev=0x0805bbc4 _ZTV23CHBProcessEventReceiver=0x0807d840 _ZN23CHBProcessEventReceiverC1EP18CHBRootServiceStub=0x0806e434 _ZN27CHBProcessEventReceiverBaseC2Ev=0x0805ee2c _ZN23CHBProcessEventReceiverD1Ev=0x0806e234 _ZN23CHBProcessEventReceiverD0Ev=0x0806e504 _ZN27CHBProcessEventReceiverBaseD2Ev=0x0805ee50 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CHBRootServiceStub;

struct CHBEventData {
    int m_0;
};

struct CHBReceivedEvent {
    char m_0[24];
    CHBEventData m_data;
};

struct CHBThreadEventReceiverBase {
    CHBThreadEventReceiverBase();
    virtual ~CHBThreadEventReceiverBase();
    int m_4[3];
};

struct CHBThreadEventReceiver : CHBThreadEventReceiverBase {
    CHBThreadEventReceiver(CHBRootServiceStub *stub);
    virtual ~CHBThreadEventReceiver();
    CHBRootServiceStub *m_stub;
};

CHBThreadEventReceiver::CHBThreadEventReceiver(CHBRootServiceStub *stub) : m_stub(stub)
{
}

CHBThreadEventReceiver::~CHBThreadEventReceiver()
{
    m_stub = 0;
}

struct CHBComponentEventReceiverBase {
    CHBComponentEventReceiverBase();
    virtual ~CHBComponentEventReceiverBase();
    int m_4[3];
};

struct CHBComponentEventReceiver : CHBComponentEventReceiverBase {
    CHBComponentEventReceiver(CHBRootServiceStub *stub);
    virtual ~CHBComponentEventReceiver();
    void onEvent(CHBReceivedEvent *event) __asm__("FUN_0806e614");
    CHBRootServiceStub *m_stub;
};

CHBComponentEventReceiver::CHBComponentEventReceiver(CHBRootServiceStub *stub) : m_stub(stub)
{
}

CHBComponentEventReceiver::~CHBComponentEventReceiver()
{
    m_stub = 0;
}

struct CHBWatchdogEventReceiverBase {
    CHBWatchdogEventReceiverBase();
    virtual ~CHBWatchdogEventReceiverBase();
    int m_4[3];
};

struct CHBWatchdogEventReceiver : CHBWatchdogEventReceiverBase {
    CHBWatchdogEventReceiver(CHBRootServiceStub *stub);
    virtual ~CHBWatchdogEventReceiver();
    CHBRootServiceStub *m_stub;
};

CHBWatchdogEventReceiver::CHBWatchdogEventReceiver(CHBRootServiceStub *stub) : m_stub(stub)
{
}

CHBWatchdogEventReceiver::~CHBWatchdogEventReceiver()
{
    m_stub = 0;
}

struct CHBProcessEventReceiverBase {
    CHBProcessEventReceiverBase();
    virtual ~CHBProcessEventReceiverBase();
    int m_4[3];
};

struct CHBProcessEventReceiver : CHBProcessEventReceiverBase {
    CHBProcessEventReceiver(CHBRootServiceStub *stub);
    virtual ~CHBProcessEventReceiver();
    CHBRootServiceStub *m_stub;
};

CHBProcessEventReceiver::CHBProcessEventReceiver(CHBRootServiceStub *stub) : m_stub(stub)
{
}

CHBProcessEventReceiver::~CHBProcessEventReceiver()
{
    m_stub = 0;
}

void addThreadListener(CHBThreadEventReceiver *receiver) __asm__("FUN_0805b930");
void addComponentListener(CHBComponentEventReceiver *receiver) __asm__("FUN_08047a54");
void addWatchdogListener(CHBWatchdogEventReceiver *receiver) __asm__("FUN_0805bd28");
void addProcessListener(CHBProcessEventReceiver *receiver) __asm__("FUN_0805efc4");
void removeThreadListener(CHBThreadEventReceiver *receiver) __asm__("FUN_0805b94c");
void removeComponentListener(CHBComponentEventReceiver *receiver) __asm__("FUN_08047a70");
void removeWatchdogListener(CHBWatchdogEventReceiver *receiver) __asm__("FUN_0805bd44");
void removeProcessListener(CHBProcessEventReceiver *receiver) __asm__("FUN_0805efe0");

class CInterfaceVersion {
public:
    CInterfaceVersion(short major, short minor);

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CHBChannel {
public:
    bool operator==(const CHBChannel &other) const __asm__("FUN_0804c938");

private:
    int m_0[2];
};

class CHBMessage {
public:
    void *castTo(const void *type) __asm__("FUN_080628e4");

    char m_0[28];
    CHBChannel m_receiver;
};

class CHBRootServiceRequest;
class CHBStubNotification;
extern const char rootServiceRequestType[] __asm__("d_08080cfc");
extern const char stubNotificationType[] __asm__("d_08080354");

static inline CHBRootServiceRequest *toRequest(CHBMessage *message)
{
    return message ? (CHBRootServiceRequest *)message->castTo(rootServiceRequestType) : 0;
}

static inline CHBStubNotification *toNotification(CHBMessage *message)
{
    return message ? (CHBStubNotification *)message->castTo(stubNotificationType) : 0;
}

class CHBRootServiceStubBase {
public:
    CHBRootServiceStubBase();
    virtual ~CHBRootServiceStubBase();
    virtual void onMessage(CHBMessage *message);
    virtual CInterfaceVersion interfaceVersion();
    virtual void vf16();
    virtual void vf20();
    virtual void vf24();
    virtual void componentUnloaded(const CHBEventData &data);
    virtual void vf32();
    virtual void vf36();
    virtual void vf40();
    virtual void vf44();
    virtual void processTerminated(const CHBEventData &data);

protected:
    char m_4[48];
    CHBChannel m_address;
    char m_60[48];
};

class CHBRootServiceStub : public CHBRootServiceStubBase {
public:
    CHBRootServiceStub();
    virtual ~CHBRootServiceStub();
    virtual void onMessage(CHBMessage *message) __asm__("FUN_0806e978");
    virtual CInterfaceVersion interfaceVersion() __asm__("FUN_0806e714");
    void onComponentEvent(CHBReceivedEvent *event) __asm__("FUN_0806e032");
    void onProcessEvent(CHBReceivedEvent *event) __asm__("FUN_0806e048");
    void onRequest(CHBRootServiceRequest *request) __asm__("FUN_0806e738");
    void onNotification(CHBStubNotification *notification) __asm__("FUN_0806e7dc");

private:
    CHBThreadEventReceiver m_threads;
    CHBComponentEventReceiver m_components;
    CHBWatchdogEventReceiver m_watchdog;
    CHBProcessEventReceiver m_processes;
};

CHBRootServiceStub::CHBRootServiceStub()
    : m_threads(this), m_components(this), m_watchdog(this), m_processes(this)
{
    addThreadListener(&m_threads);
    addComponentListener(&m_components);
    addWatchdogListener(&m_watchdog);
    addProcessListener(&m_processes);
}

CHBRootServiceStub::~CHBRootServiceStub()
{
    removeProcessListener(&m_processes);
    removeWatchdogListener(&m_watchdog);
    removeComponentListener(&m_components);
    removeThreadListener(&m_threads);
}

CInterfaceVersion CHBRootServiceStub::interfaceVersion()
{
    return CInterfaceVersion(0, 1);
}

void CHBRootServiceStub::onMessage(CHBMessage *message)
{
    if (!(message->m_receiver == m_address)) {
        hbAssertFailed(100, "CHBRootServiceStub.cpp");
        return;
    }
    if (CHBRootServiceRequest *request = toRequest(message)) {
        onRequest(request);
    } else {
        CHBStubNotification *notification = toNotification(message);
        if (!notification)
            hbAssertFailed(110, "CHBRootServiceStub.cpp");
        else
            onNotification(notification);
    }
}

void CHBRootServiceStub::onComponentEvent(CHBReceivedEvent *event)
{
    componentUnloaded(event->m_data);
}

void CHBRootServiceStub::onProcessEvent(CHBReceivedEvent *event)
{
    processTerminated(event->m_data);
}

void CHBComponentEventReceiver::onEvent(CHBReceivedEvent *event)
{
    m_stub->onComponentEvent(event);
}
