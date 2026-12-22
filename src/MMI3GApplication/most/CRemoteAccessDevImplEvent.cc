/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 strlen=0x0804cc08 */
#include "CHBTrace.h"

extern const CHBTraceInfo eventInfo __asm__("d_09cf6c48");
extern const char activatedText[] __asm__("d_095de68c");
extern const char noCommandText[] __asm__("d_095de6a4");
extern const char deactivatedText[] __asm__("d_095de6b8");
extern const char notificationText[] __asm__("d_095de6d0");
extern const char unsupportedText[] __asm__("d_095de6f4");

extern "C" unsigned strlen(const char *text);

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const char *text, int length);
    void operator<<(const char *text) 
    {
        int length = strlen(text);
        write(text, length);
    }

private:
    int m_4[4];
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
};

class CRemoteCommandProperty {
public:
    int setOutput(const CHBMemoryStream &stream) __asm__("FUN_0875997c");
    int send() __asm__("FUN_08099b1a");
};

class CMostListener {
public:
    int m_0[8];
};

class CRemoteAccessProperties {
public:
    void addListener(CMostListener &listener) __asm__("FUN_0808eec8");
    void removeListener(CMostListener &listener) __asm__("FUN_0808ee78");

    char m_0[1680];
    CRemoteCommandProperty m_1680;
};

class CRemoteAccessDevImpl {
public:
    void processEvent(const CMostMessage &message) __asm__("FUN_087429ac");

private:
    void processDeviceInfoEvent(const CMostMessage &message) __asm__("FUN_0874279c");

    char m_0[128];
    CMostListener m_128;
    CRemoteAccessProperties *m_160;
};

void CRemoteAccessDevImpl::processEvent(const CMostMessage &message)
{
    CHBTrace trace(&eventInfo);
    switch (message.m_20) {
    case 12: {
        trace.info(activatedText);
        CHBMemoryStream stream;
        stream << noCommandText;
        m_160->m_1680.setOutput(stream);
        m_160->m_1680.send();
        m_160->addListener(m_128);
        break;
    }
    case 13:
        trace.info(deactivatedText);
        m_160->removeListener(m_128);
        break;
    case 17:
        if (trace.isEnabled(64))
            trace.debug(notificationText, message.m_26);
        break;
    case 0:
    case 1:
    case 2:
    case 6:
    case 8:
    case 16:
        processDeviceInfoEvent(message);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(unsupportedText, message.m_20, message.m_26);
        break;
    }
}
