/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo deviceInfo __asm__("d_09cf6ac0");
extern const char eventText[] __asm__("d_095dd370");
extern const char activatedText[] __asm__("d_095dd3b0");
extern const char deactivatedText[] __asm__("d_095dd3ec");
extern const char unhandledText[] __asm__("d_095dd418");
extern const char sourceFile[] __asm__("d_095dbefc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
const char *dtcpFunctionName(int function) __asm__("FUN_0873cc40");

struct CDeviceInfo {
    int m_reason;
    unsigned short m_key;
    unsigned short m_function;
};

struct CMostMessage {
    int m_0[5];
    CDeviceInfo m_20;
};

class CMostProperty {
public:
    virtual ~CMostProperty();
    virtual void cancel();
};

class CMostDeviceRegistry {
public:
    CMostProperty &controlProperty() { return m_5844; }
    CMostProperty &statusProperty() { return m_6364; }
    CMostProperty &cipherStatusProperty() { return m_6884; }
    CMostProperty &infoProperty() { return m_7312; }
    unsigned short key() const { return m_4 << 8 | m_5; }
    bool hasKey(const unsigned short &key) const { return this->key() == key; }

    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    char m_6[5838];
    CMostProperty m_5844;
    char m_5848[516];
    CMostProperty m_6364;
    char m_6368[516];
    CMostProperty m_6884;
    char m_6888[424];
    CMostProperty m_7312;
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void processDeviceInfoEvent(const CMostMessage &message) __asm__("FUN_08740f64");

private:
    void processMOSTDeviceInfo(const CDeviceInfo &info) __asm__("FUN_0874053c");
    void onDeviceDetached(unsigned short key) __asm__("FUN_0873cf54");

    int m_0[21];
    CMostDeviceRegistry *m_84;
};

void CPDTCPCommunicationNvidiaDSP::processDeviceInfoEvent(const CMostMessage &message)
{
    CHBTrace trace(&deviceInfo);
    const CDeviceInfo &info = message.m_20;
    if (trace.isEnabled(64)) {
        unsigned short key = message.m_20.m_key;
        unsigned short function = message.m_20.m_function;
        const char *name = dtcpFunctionName(function);
        trace.debug(eventText, key, name, function, message.m_20.m_reason);
    }
    switch (message.m_20.m_reason) {
    case 12:
        if (trace.isEnabled(64))
            trace.debug(activatedText, info.m_key);
        break;
    case 13:
        if (!m_84->hasKey(info.m_key)) {
            hbAssertFailed(352, sourceFile);
        } else {
            trace.info(deactivatedText);
            m_84->controlProperty().cancel();
            m_84->statusProperty().cancel();
            m_84->cipherStatusProperty().cancel();
            m_84->infoProperty().cancel();
            onDeviceDetached(info.m_key);
        }
        break;
    case 1:
    case 8:
        processMOSTDeviceInfo(info);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(unhandledText, info.m_function);
        break;
    }
}
