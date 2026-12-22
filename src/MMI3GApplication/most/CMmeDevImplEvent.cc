/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo eventInfo __asm__("d_09cf67fc");
extern const char connectText[] __asm__("d_095dad90");
extern const char disconnectText[] __asm__("d_095dadb0");
extern const char defaultText[] __asm__("d_095dadd0");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

class CMostProperty {
public:
    int m_0;
};

class CConnectResult : public CMostProperty {
public:
    unsigned char sink() const __asm__("FUN_087559dc");
};

class CDisconnectResult : public CMostProperty {
public:
    unsigned char sink() const __asm__("FUN_08755c8c");
};

class CSinkNameResult : public CMostProperty {
};

class CSinkInfoResult : public CMostProperty {
};

struct CAudioDevice {
    char m_0[8312];
    CConnectResult m_8312;
    char m_8316[468];
    CDisconnectResult m_8784;
    char m_8788[5436];
    CSinkNameResult m_14224;
    char m_14228[400];
    CSinkInfoResult m_14628;
};

class CMostDevImpl {
public:
    void processEvent(const CMostMessage &message) __asm__("FUN_08fe608c");
};

class CMmeDevImpl : public CMostDevImpl {
public:
    void processEvent(const CMostMessage &message) __asm__("FUN_0873b6f8");

private:
    void onSTARTRESULT(const CMostMessage &message, CMostProperty &property, unsigned char sink, unsigned short function) __asm__("FUN_0873b56c");
    void onSinkNameGet(const CMostMessage &message, CSinkNameResult &result) __asm__("FUN_0873b48c");
    void onSinkInfoGet(const CMostMessage &message, CSinkInfoResult &result) __asm__("FUN_0873b224");

    int m_0[149];
    CAudioDevice *m_596;
};

void CMmeDevImpl::processEvent(const CMostMessage &message)
{
    CHBTrace trace(&eventInfo);
    switch (message.m_26) {
    case 273:
        if (message.m_20 == 8) {
            CConnectResult &result = m_596->m_8312;
            if (trace.isEnabled(64))
                trace.debug(connectText, result.sink());
            onSTARTRESULT(message, result, result.sink(), 273);
        }
        break;
    case 274:
        if (message.m_20 == 8) {
            CDisconnectResult &result = m_596->m_8784;
            if (trace.isEnabled(64))
                trace.debug(disconnectText, result.sink());
            onSTARTRESULT(message, result, result.sink(), 274);
        }
        break;
    case 276:
        if (message.m_20 == 1)
            onSinkNameGet(message, m_596->m_14224);
        break;
    case 272:
        if (message.m_20 == 1)
            onSinkInfoGet(message, m_596->m_14628);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(defaultText, message.m_26, message.m_20);
        CMostDevImpl::processEvent(message);
        break;
    }
}
