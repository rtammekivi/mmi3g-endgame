/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CIOCLinDeviceBaseC2Ev=0x080b44a4 _ZN16CIOCLinTimerBaseC2Ev=0x0808581c _ZN16CIOCLinQueueInitC1Ev=0x08905b54 _ZN12CIOCLinTimerC1EP16CIOCLinTimerBase=0x08094968 _ZN20CIOCLinDevicesLayoutC1EPv=0x0891849c _ZTV20CIOCLinDevicesLayout=0x096c9730 _Znwj=0x0807e738 memset=0x0804b7cc */
typedef unsigned size_t;
void *operator new(size_t size);
extern "C" void *memset(void *target, int value, size_t size);

class CIOCLinDeviceBase {
public:
    CIOCLinDeviceBase();
    virtual ~CIOCLinDeviceBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();

    int m_4[3];
};

class CIOCLinTimerBase {
public:
    CIOCLinTimerBase();
    virtual ~CIOCLinTimerBase();

    int m_4[3];
};

class CIOCLinTimer {
public:
    CIOCLinTimer(CIOCLinTimerBase *listener);

    int m_0[4];
};

struct CIOCLinRequestState {
    CIOCLinRequestState() { memset(this, 0, sizeof(*this)); }

    long long m_key;
    int m_operation;
    char m_expected;
    char m_received;
};

class CIOCLinQueueInit {
public:
    CIOCLinQueueInit();

    int m_0[13];
};

void *createLinDevice(int instance, void *client, int options) __asm__("FUN_084dff14");

class CIOCLinDevicesLayout : public CIOCLinDeviceBase, public CIOCLinTimerBase {
public:
    CIOCLinDevicesLayout(void *stub);
    virtual ~CIOCLinDevicesLayout();
    void resetRequest() __asm__("FUN_08917f38");

    void *m_stub;
    void *m_device;
    CIOCLinRequestState m_request;
    CIOCLinQueueInit m_queue;
    int m_busy;
    int m_connected;
    CIOCLinTimer *m_timers[2];
};

CIOCLinDevicesLayout::CIOCLinDevicesLayout(void *stub)
    : m_stub(stub), m_device(createLinDevice(1, this, 0)), m_busy(0), m_connected(0), m_timers()
{
    resetRequest();
    for (unsigned char i = 0; i <= 1; i++)
        m_timers[i] = new CIOCLinTimer(this);
}
