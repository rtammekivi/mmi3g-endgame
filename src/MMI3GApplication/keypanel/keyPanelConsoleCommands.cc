/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CKeyEventC1Ev=0x087078f4 _ZN9CKeyEventD1Ev=0x08707940 _ZN13CEncoderEventC1Ev=0x0870794e _ZN13CEncoderEventD1Ev=0x087079a4 */
#include "CKeyPanelDevCtrl.h"

enum { RESULT_DATA = 514, RESULT_DATA_INVALID = 515 };
enum { UPDATE_KEY = 0xc0000000, UPDATE_ENCODER = 0xc0000001 };

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(const CConsoleCommand *command, const CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");

class CKeyPanelConsumerBase {
public:
    virtual ~CKeyPanelConsumerBase();

private:
    int m_data[4];
};

class CKeyPanelConsumer {
public:
    virtual ~CKeyPanelConsumer();
};

class CKeyPanelDevCtrlProxy {
public:
    void subscribe(unsigned event, CKeyPanelConsumer *consumer) __asm__("FUN_087081d8");
    void unsubscribe(unsigned event, CKeyPanelConsumer *consumer) __asm__("FUN_087081ec");
    const CKeyEvent &getKey() const { return m_key; }
    const CEncoderEvent &getEncoder() const { return m_encoder; }

private:
    int m_data[25];
    CKeyEvent m_key;
    CEncoderEvent m_encoder;
};

struct CKeyPanelConsumerEvent {
    int m_data[5];
    CKeyPanelDevCtrlProxy *m_proxy;
    int m_result;
    unsigned m_updateID;
};

class CKeyPanelNotificationConsumer : public CKeyPanelConsumerBase, public CKeyPanelConsumer {
public:
    void processEvent(const CKeyPanelConsumerEvent &event) __asm__("FUN_085fb2e4");
};

bool connectNotificationConsumer() __asm__("FUN_085fb3e8");
int testNotifyKeys() __asm__("FUN_085fb454");
int testNotifyEncoder() __asm__("FUN_085fb4dc");
int testKeyInput() __asm__("FUN_085fb564");
int testEncoderInput() __asm__("FUN_085fb61c");

extern CKeyPanelDevCtrl *keyPanelDevCtrl __asm__("d_09a383b0");
extern CKeyPanelNotificationConsumer *notificationConsumer __asm__("d_09a383b4");
extern CKeyPanelDevCtrlProxy *notificationProxy __asm__("d_09a383b8");
extern const CConsoleCommand commandNotifyKeys __asm__("d_09ce29b4");
extern const CConsoleCommand commandNotifyEncoder __asm__("d_09ce2988");
extern const CConsoleCommand commandKeyInput __asm__("d_09ce29f8");
extern const CConsoleCommand commandEncoderInput __asm__("d_09ce29dc");
extern const CConsoleArg argumentNotifyKeys __asm__("d_09ce29a4");
extern const CConsoleArg argumentNotifyEncoder __asm__("d_09ce2978");
extern const CConsoleArg argumentKey __asm__("d_09ce2968");
extern const CConsoleArg argumentKeyType __asm__("d_09ce2958");
extern const CConsoleArg argumentKeySource __asm__("d_09ce2948");
extern const CConsoleArg argumentEncoderIndex __asm__("d_09ce2938");
extern const CConsoleArg argumentEncoderSource __asm__("d_09ce2928");
extern const CConsoleArg argumentEncoderIncrements __asm__("d_09ce2918");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09ce29d0");
extern const CHBTraceInfo traceTestInput __asm__("d_09ce2a14");
extern const char sNoProxy[] __asm__("s_0959ae3c");
extern const char sDataInvalid[] __asm__("s_0959ae78");
extern const char sKey[] __asm__("s_0959aec0");
extern const char sEncoder[] __asm__("s_0959af14");
extern const char sUnknownResult[] __asm__("s_0959af68");

static inline CKeyPanelConsumer *getConsumer()
{
    CKeyPanelConsumer *consumer = 0;
    if (notificationConsumer)
        consumer = notificationConsumer;
    return consumer;
}

void CKeyPanelNotificationConsumer::processEvent(const CKeyPanelConsumerEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    CKeyPanelDevCtrlProxy *proxy = event.m_proxy;
    if (!proxy) {
        trace.info(sNoProxy);
        return;
    }
    int result = event.m_result;
    unsigned updateID = event.m_updateID;
    switch (result) {
    case RESULT_DATA_INVALID:
        trace.info(sDataInvalid, updateID);
        break;
    case RESULT_DATA:
        if (updateID == UPDATE_KEY)
            trace.info(sKey, proxy->getKey().m_source, proxy->getKey().m_key, proxy->getKey().m_type);
        else if (updateID == UPDATE_ENCODER)
            trace.info(sEncoder, proxy->getEncoder().m_source, proxy->getEncoder().m_index, proxy->getEncoder().m_increments);
        break;
    default:
        trace.info(sUnknownResult, result, updateID);
        break;
    }
}

int testNotifyKeys()
{
    if (connectNotificationConsumer()) {
        int enable = 0;
        getArgInt(&commandNotifyKeys, &argumentNotifyKeys, &enable);
        if (enable)
            notificationProxy->subscribe(UPDATE_KEY, getConsumer());
        else
            notificationProxy->unsubscribe(UPDATE_KEY, getConsumer());
    }
    return 0;
}

int testNotifyEncoder()
{
    if (connectNotificationConsumer()) {
        int enable = 0;
        getArgInt(&commandNotifyEncoder, &argumentNotifyEncoder, &enable);
        if (enable)
            notificationProxy->subscribe(UPDATE_ENCODER, getConsumer());
        else
            notificationProxy->unsubscribe(UPDATE_ENCODER, getConsumer());
    }
    return 0;
}

int testKeyInput()
{
    CHBTrace trace(&traceTestInput);
    if (keyPanelDevCtrl) {
        int key = 0;
        int type = 0;
        int source = 0;
        getArgInt(&commandKeyInput, &argumentKey, &key);
        getArgInt(&commandKeyInput, &argumentKeyType, &type);
        getArgInt(&commandKeyInput, &argumentKeySource, &source);
        CKeyEvent event;
        event.m_key = key;
        event.m_type = type;
        if (source == 0)
            event.m_source = KEYSOURCE_FRONT;
        else
            event.m_source = source;
        keyPanelDevCtrl->updateKey(event);
    }
    return 0;
}

int testEncoderInput()
{
    CHBTrace trace(&traceTestInput);
    if (keyPanelDevCtrl) {
        int index = 0;
        int source = 0;
        int increments = 0;
        getArgInt(&commandEncoderInput, &argumentEncoderIndex, &index);
        getArgInt(&commandEncoderInput, &argumentEncoderSource, &source);
        getArgInt(&commandEncoderInput, &argumentEncoderIncrements, &increments);
        CEncoderEvent event;
        event.m_index = index;
        if (source == 0)
            event.m_source = KEYSOURCE_FRONT;
        else
            event.m_source = source;
        event.m_increments = increments;
        keyPanelDevCtrl->updateEncoder(event);
    }
    return 0;
}
