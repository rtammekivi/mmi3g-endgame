/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN26CSPLoaderControlClientBaseC2EPv=0x080734c8 _ZN26CSPLoaderControlClientBaseD2Ev=0x08073534 _ZN26CSPLoaderControlClientBaseD1Ev=0x080735b4 _ZN26CSPLoaderControlClientBaseD0Ev=0x08073634 _ZN26CSPLoaderControlClientBase9onMessageEP10CHBMessage=0x08073848 _ZTV26CSPLoaderControlClientBase=0x0807de84 _ZN18CHBClient_08074198C2Ev=0x08074198 _ZN18CHBClient_08074198D2Ev=0x080741bc _ZN20CHBListener_080719f0C2Ev=0x080719f0 _ZN20CHBListener_080719f0D2Ev=0x08071a08 _ZdlPv=0x08054dcc */
struct CHBMessage {
    int m_0[6];
    int m_id;
    int m_code;
    int m_32;
};

enum LoaderValue {
    loaderValueMax = 0x7fffffff
};

struct LoaderState0 {
    int m_0;
};

struct LoaderState1 {
    int m_0;
};

struct LoaderState2 {
    int m_0;
};
class CHBClient_08074198;
class CHBListener_080719f0;

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

class CSPLoaderControlBroker {
public:
    static CSPLoaderControlBroker *attach(void *context, CHBListener_080719f0 *listener) __asm__("FUN_08073998");
    void detach(CHBClient_08074198 *client) __asm__("FUN_08073a38");
    void removeListener(CHBListener_080719f0 *listener) __asm__("FUN_080739c8");
    void request(int id, CHBClient_08074198 *client) __asm__("FUN_08073a10");
    void cancel(int id, CHBClient_08074198 *client) __asm__("FUN_08073a24");

    char m_0[100];
    LoaderState0 m_100;
    char m_104[264];
    LoaderState1 m_368;
    char m_372[376];
    LoaderState2 m_748;
    int m_752;
    int m_756;
    int m_760;
};

class CHBClient_08074198 {
public:
    CHBClient_08074198();
    virtual ~CHBClient_08074198();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBListener_080719f0 {
public:
    CHBListener_080719f0();
    virtual ~CHBListener_080719f0();
    virtual void notify1() = 0;
    virtual void notify2() = 0;
};

class CSPLoaderControlClientBase : public CHBClient_08074198, public CHBListener_080719f0 {
public:
    CSPLoaderControlClientBase(void *context);
    virtual ~CSPLoaderControlClientBase();
    virtual void onMessage(CHBMessage *msg);
    virtual void vf3(LoaderState0 *state, const LoaderValue &value) __asm__("FUN_080736f8");
    virtual void vf4(LoaderState1 *state, const LoaderValue &value) __asm__("FUN_0807370c");
    virtual void vf5(LoaderState2 *state, const LoaderValue &value) __asm__("FUN_08073720");
    virtual void vf6(int id) __asm__("FUN_08073734");
    virtual void vf7(int id) __asm__("FUN_08073748");
    virtual void vf8(int id) __asm__("FUN_0807375c");
    virtual void vf9(int id) __asm__("FUN_08073770");
    virtual void vf10(int id) __asm__("FUN_08073784");
    virtual void vf11(int id) __asm__("FUN_08073798");
    virtual void vf12(int id) __asm__("FUN_080737ac");
    virtual void vf13(int id) __asm__("FUN_080737c0");
    virtual void vf14(int id) __asm__("FUN_080737d4");
    virtual void vf15(int id) __asm__("FUN_080737e8");
    virtual void vf16() __asm__("FUN_080737fc");
    virtual void notify1() __asm__("FUN_0807381c");
    virtual void notify2() __asm__("FUN_08073838");

    void request(int id, bool start) __asm__("FUN_080736b0");

private:
    CSPLoaderControlBroker *m_broker;
    int m_24;
};

extern const char sourceFile[] __asm__("s_0807def0");

CSPLoaderControlClientBase::CSPLoaderControlClientBase(void *context)
{
    m_broker = 0;
    m_24 = 0;
    m_broker = CSPLoaderControlBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPLoaderControlClientBase::~CSPLoaderControlClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPLoaderControlClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

void CSPLoaderControlClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(192, sourceFile);
        return;
    }
    int id = msg->m_id;
    int code = msg->m_code;
    int status = msg->m_32;
    m_24 = status;
    LoaderValue value;
    switch (id) {
    case 0x202:
    case 0x203:
        switch ((unsigned)code) {
        case 0xc0000000:
            value = (LoaderValue)m_broker->m_752;
            vf3(&m_broker->m_100, value);
            break;
        case 0xc0000001:
            value = (LoaderValue)m_broker->m_756;
            vf4(&m_broker->m_368, value);
            break;
        case 0xc0000002:
            value = (LoaderValue)m_broker->m_760;
            vf5(&m_broker->m_748, value);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (code) {
        case 7:
            vf13(id);
            break;
        case 3:
            vf9(id);
            break;
        case 6:
            vf12(id);
            break;
        case 4:
            vf10(id);
            break;
        case 2:
            vf8(id);
            break;
        case 5:
            vf11(id);
            break;
        case 8:
            vf14(id);
            break;
        case 9:
            vf15(id);
            break;
        case 0:
            vf6(id);
            break;
        case 1:
            vf7(id);
            break;
        }
        break;
    }
}
