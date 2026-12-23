/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x08054dcc _ZTV15CDriveInfoEvent=0x0807a0b4 _ZN9CDiscInfoC1ERKS_=0x0806597c _ZN18CDriveInfoEventBaseC2ERK9CDiscInfo=0x0806597c _ZN19CDriveInfoEventBaseC2ERK9CDiscInfo=0x0806597c _ZN19CDriveInfoEventBaseD2Ev=0x080659b8 _ZN15CDriveInfoEventC1ERK9CDiscInfo=0x080659e8 _ZN15CDriveInfoEventD0Ev=0x08066e78 */
class CDiscInfo;
class CDiscInfoEvent;

class CDriveInfoEventBase {
public:
    CDriveInfoEventBase(const CDiscInfo &info);
    virtual ~CDriveInfoEventBase();

private:
    char m_4[204];
};

class CDriveInfoEvent : public CDriveInfoEventBase {
public:
    CDriveInfoEvent(const CDiscInfo &info);
    virtual ~CDriveInfoEvent();
};

CDriveInfoEvent::CDriveInfoEvent(const CDiscInfo &info) : CDriveInfoEventBase(info)
{
}

CDriveInfoEvent::~CDriveInfoEvent()
{
}

class CDriveInfoListener {
public:
    virtual ~CDriveInfoListener();
    virtual void onDriveInfo(CDriveInfoEvent *event);
};

typedef void (*CEventHandler)(void *event, void *listener);
void handleDriveInfo(CDriveInfoEvent *event, CDriveInfoListener *listener) __asm__("FUN_080671e8");

void handleDriveInfo(CDriveInfoEvent *event, CDriveInfoListener *listener)
{
    listener->onDriveInfo(event);
}

extern const char discInfoEventType[] __asm__("d_08080a50");
void handleDiscInfo(void *event, void *listener) __asm__("FUN_08067202");

class CDiscInfoEvent {
public:
    void deliver(int priority) __asm__("FUN_08066e20");
    void deliverBase(int priority) __asm__("FUN_0804ecec");
    void deliverTo(int priority, const void *type, CEventHandler handler) __asm__("FUN_0804ecfc");
};

void CDiscInfoEvent::deliver(int priority)
{
    deliverBase(priority);
    deliverTo(priority, discInfoEventType, handleDiscInfo);
}
