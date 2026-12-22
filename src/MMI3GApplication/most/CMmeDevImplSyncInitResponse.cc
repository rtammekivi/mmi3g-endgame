/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo responseInfo __asm__("d_09cf67e4");
extern const char eventTypeText[] __asm__("d_095dabb8");
extern const char connectText[] __asm__("d_095dabec");
extern const char disconnectText[] __asm__("d_095dac0c");
extern const char retryText[] __asm__("d_095dac30");
extern const char requestErrorText[] __asm__("d_095dac50");
extern const char unknownText[] __asm__("d_095dac70");
extern const char errorText[] __asm__("d_095dac88");

struct CSinkRequest {
    int m_0;
    int m_4;
    unsigned m_8;
    int m_12;
    int m_16;
};


class CMostProperty {
public:
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CConnectResult : public CMostProperty {
public:
    int setSink(int sink) __asm__("FUN_08755a14");

private:
    int m_0[118];
};

class CDisconnectResult : public CMostProperty {
public:
    int setSink(int sink) __asm__("FUN_08755ca8");

private:
    int m_0[118];
};

struct CAudioDevice {
    char m_0[8312];
    CConnectResult m_8312;
    CDisconnectResult m_8784;
};

class CSyncStatus {
public:
    int value() const { return m_0; }

private:
    int m_0;
};

class CSyncRouting {
public:
    int status() const { return m_152.value(); }

private:
    int m_0[38];
    CSyncStatus m_152;
};

class CSyncController {
public:
    const CSyncRouting &routing() const { return *m_52; }

private:
    int m_0[13];
    CSyncRouting *m_52;
    int m_56[102];
};

class CMmeDevImpl {
public:
    void processSyncInitResponse(const CSinkRequest &request, CMostProperty &property, int sink, unsigned operation) __asm__("FUN_0873a6c0");

private:
    void sendError(CMostProperty &property, int code, unsigned char info, int target) __asm__("FUN_0873a610");

    int m_0[32];
    CSyncController m_128;
    int m_592;
    CAudioDevice *m_596;
    int m_600[7];
    int m_628;
};

void CMmeDevImpl::processSyncInitResponse(const CSinkRequest &request, CMostProperty &property, int sink, unsigned operation)
{
    CHBTrace trace(&responseInfo);
    if (trace.isEnabled(64))
        trace.debug(eventTypeText, request.m_4);
    if (request.m_4 == 512) {
        switch (m_128.routing().status()) {
        case 0:
            switch (operation) {
            case 0x80000000: {
                CConnectResult &result = m_596->m_8312;
                trace.info(connectText, sink);
                result.setSink(sink);
                result.setTarget(m_628);
                result.send();
                m_592 = 0;
                break;
            }
            case 0x80000001: {
                CDisconnectResult &result = m_596->m_8784;
                trace.info(disconnectText, sink);
                result.setSink(sink);
                result.setTarget(m_628);
                result.send();
                m_592 = 0;
                break;
            }
            }
            break;
        case 1:
            trace.warning(retryText);
            sendError(property, 64, 0, m_628);
            m_592 = 0;
            break;
        case 2:
            trace.warning(requestErrorText);
            sendError(property, 32, 0, m_628);
            m_592 = 0;
            break;
        default:
            trace.warning(unknownText);
            sendError(property, 32, 0, m_628);
            m_592 = 0;
            break;
        }
    } else {
        trace.warning(errorText);
        sendError(property, 32, 0, m_628);
        m_592 = 0;
    }
}
