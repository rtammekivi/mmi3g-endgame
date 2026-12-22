/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo implInfo __asm__("d_09cf66f4");
extern const CHBTraceInfo propertyInfo __asm__("d_09cf670c");
extern const char sendUnhandled[] __asm__("d_095da3ac");
extern const char echoEntered[] __asm__("d_095da3e0");
extern const char echoActivated[] __asm__("d_095da414");
extern const char echoDeactivated[] __asm__("d_095da458");
extern const char echoRemoved[] __asm__("d_095da4a0");
extern const char echoUnhandled[] __asm__("d_095da4d8");
extern const char reasonActivated[] __asm__("d_095da50c");
extern const char reasonDeactivated[] __asm__("d_095da52c");
extern const char reasonUnhandled[] __asm__("d_095da550");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
    char m_28[8];
    int m_36;
};

class CMostEchoProperty {
public:
    int getState() __asm__("FUN_0874d764");
    int getData() __asm__("FUN_0874d780");
    int setData(int data) __asm__("FUN_0874d79c");
    void setSource(int source) __asm__("FUN_08099c64");
    void setError(int error) __asm__("FUN_08099cbe");
    void setResult(int result, int value) __asm__("FUN_08099cfe");
    int send() __asm__("FUN_08099b1a");
};

class CMostSendProperty;

struct CTestabilityProperties {
    char *sendProperty() { return m_0 + 184; }
    char *echoProperty() { return m_0 + 704; }
    char m_0[1024];
};

class CPEnhancedTestabilityDevImpl {
public:
    void onSendViaMHP(const CMostMessage &message) __asm__("FUN_087397f8");
    void onEchoViaMHPStart(const CMostMessage &message, CMostEchoProperty *property) __asm__("FUN_0873987c");
    void onEchoViaMHP(const CMostMessage &message) __asm__("FUN_0873994c");
    void onMessage(const CMostMessage &message) __asm__("FUN_087399f0");

private:
    void onSendStart(const CMostMessage &message, CMostSendProperty *property) __asm__("FUN_087395c4");
    void onSendResult(const CMostMessage &message, CMostSendProperty *property) __asm__("FUN_08739524");

    char m_0[144];
    CTestabilityProperties *m_144;
};

void CPEnhancedTestabilityDevImpl::onSendViaMHP(const CMostMessage &message)
{
    CHBTrace trace(&implInfo);
    CMostSendProperty *property = (CMostSendProperty *)m_144->sendProperty();
    switch (message.m_20) {
    case 8:
        onSendStart(message, property);
        break;
    case 23:
        onSendResult(message, property);
        break;
    default:
        trace.warning(sendUnhandled, message.m_20);
        break;
    }
}

void CPEnhancedTestabilityDevImpl::onEchoViaMHPStart(const CMostMessage &message, CMostEchoProperty *property)
{
    CHBTrace trace(&propertyInfo);
    trace.info(echoEntered);
    property->setData(property->getData());
    property->setSource(message.m_36);
    switch (property->getState()) {
    case 1:
        property->setResult(17, 255);
        trace.info(echoActivated);
        break;
    case 2:
        property->setResult(18, 255);
        trace.info(echoDeactivated);
        break;
    default:
        property->setError(1);
        break;
    }
    property->send();
}

void CPEnhancedTestabilityDevImpl::onEchoViaMHP(const CMostMessage &message)
{
    CHBTrace trace(&implInfo);
    CMostEchoProperty *property = (CMostEchoProperty *)m_144->echoProperty();
    switch (message.m_20) {
    case 8:
        onEchoViaMHPStart(message, property);
        break;
    case 23:
        trace.info(echoRemoved);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(echoUnhandled, message.m_20);
        break;
    }
}

void CPEnhancedTestabilityDevImpl::onMessage(const CMostMessage &message)
{
    CHBTrace trace(&implInfo);
    switch (message.m_26) {
    case 3072:
        onSendViaMHP(message);
        break;
    case 3073:
        onEchoViaMHP(message);
        break;
    default:
        switch (message.m_20) {
        case 12:
            trace.info(reasonActivated);
            break;
        case 13:
            trace.info(reasonDeactivated);
            break;
        default:
            trace.warning(reasonUnhandled, message.m_20);
            break;
        }
        break;
    }
}
