/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN17CNvidiaDSPMessageC1Ev=0x0873a00c _ZN17CNvidiaDSPMessageC1ERKS_=0x0873a0c0 _ZN17CNvidiaDSPMessageD1Ev=0x0873a0e0 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo internalInfo __asm__("d_09cf6a78");
extern const char errorText[] __asm__("s_095db8c8");
extern const char statusText[] __asm__("s_095db900");
extern const char unexpectedText[] __asm__("s_095db91c");
extern const char mappingText[] __asm__("s_095db96c");
extern const char parametersText[] __asm__("s_095db994");
extern const char keysText[] __asm__("s_095db9c4");
extern const char storeText[] __asm__("s_095db9f4");
extern const char unexpectedStoreText[] __asm__("s_095dba34");
extern const char contentKeyText[] __asm__("s_095dba6c");
extern const char certificateText[] __asm__("s_095dbaac");
extern const char sourceMuteText[] __asm__("s_095dbaf0");
extern const char triggerAkeText[] __asm__("s_095dbb34");
extern const char unimplementedText[] __asm__("s_095dbb78");
extern const char initStatusText[] __asm__("s_095dbbc0");
extern const char finishedText[] __asm__("s_095dbbec");

const char *dtcpFunctionName(int function) __asm__("FUN_0873cc40");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");
    CHBOutputStream &operator<<(const unsigned short &value) __asm__("FUN_0805e9ba");

private:
    int m_0;
};

class CHBInputStream {
public:
    CHBInputStream &operator>>(unsigned short &value) __asm__("FUN_0805e99c");

private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(const CHBMemoryStream &other);
    ~CHBMemoryStream();
    unsigned size() const { return m_16; }
    const unsigned char *data() const __asm__("FUN_0807d964");
    void append(const CHBMemoryStream &source, unsigned length) __asm__("FUN_0807db64");

private:
    int m_8[2];
    unsigned m_16;
    int m_20;
};

class CNvidiaDSPMessage {
public:
    CNvidiaDSPMessage();
    CNvidiaDSPMessage(const CNvidiaDSPMessage &other);
    ~CNvidiaDSPMessage();
    CHBMemoryStream data() const __asm__("FUN_0873cae4");
    void setData(const CHBMemoryStream &stream) __asm__("FUN_086f06ac");
    void setAddress(unsigned short address) __asm__("FUN_0873cac8");

    int m_0[2];
    signed char m_block;
    unsigned char m_instance;
    unsigned short m_function;
    unsigned char m_operation;
    int m_16[61];
};

class CInitProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void set(int value);
};

class CMmeDeviceAudio {
public:
    CInitProperty &initProperty() { return *(CInitProperty *)(m_0 + 472); }

private:
    char m_0[1024];
};

struct CInitState {
    int m_0[10];
    int m_status;
};

struct CDeviceState {
    int m_0[4];
    CMmeDeviceAudio *m_device;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processDSPMessageInternally(const CNvidiaDSPMessage &message) __asm__("FUN_0873d028");

private:
    void onParamsLoaded(const CNvidiaDSPMessage &message) __asm__("FUN_0873cdf0");
    void send(CNvidiaDSPMessage &message) __asm__("FUN_0873cf1c");

    int m_0[16];
    CDeviceState m_64;
    int m_84[10];
    CInitState m_124;
};

void CPDTCPCommunicationNvidiaDSP::processDSPMessageInternally(const CNvidiaDSPMessage &message)
{
    CHBTrace trace(&internalInfo);
    if (message.m_block != -15)
        return;
    unsigned char operation = message.m_operation;
    if (operation == 15) {
        trace.warning(errorText, message.m_function);
        return;
    }
    switch (message.m_function) {
    case 4001:
    case 4002:
    case 4005:
        if (operation == 12) {
            if (trace.isEnabled(64))
                trace.debug(statusText, dtcpFunctionName(message.m_function));
        } else {
            trace.error(unexpectedText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 4004:
        if (operation == 12) {
            trace.info(mappingText);
            m_124.m_status |= 8;
        } else {
            trace.error(unexpectedText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 4000:
        if (operation == 12) {
            trace.info(parametersText);
        } else {
            trace.error(unexpectedText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 3841:
        if (operation == 12) {
            trace.info(keysText);
            m_124.m_status |= 16;
        } else {
            trace.error(unexpectedText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 3845:
        if (operation == 12) {
            onParamsLoaded(message);
        } else {
            trace.error(unexpectedText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 3846:
        if (operation == 2) {
            CHBMemoryStream stream;
            unsigned short position;
            CNvidiaDSPMessage reply(message);
            message.data() >> position;
            stream << position;
            reply.setData(stream);
            reply.m_operation = 12;
            trace.info(storeText, position);
            send(reply);
        } else {
            trace.error(unexpectedStoreText, dtcpFunctionName(message.m_function), operation);
        }
        break;
    case 3847:
        trace.warning(contentKeyText);
        break;
    case 3840:
        trace.warning(certificateText);
        break;
    case 3842:
        trace.error(sourceMuteText);
        break;
    case 3843:
        trace.error(triggerAkeText);
        break;
    default:
        trace.warning(unimplementedText, message.m_function);
        break;
    }
    trace.info(initStatusText, m_124.m_status);
    if (m_124.m_status == 27) {
        trace.info(finishedText);
        m_64.m_device->initProperty().set(1);
    }
}
