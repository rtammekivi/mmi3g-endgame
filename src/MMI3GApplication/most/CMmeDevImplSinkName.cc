/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo sinkNameInfo __asm__("d_09cf676c");
extern const char invalidSinkText[] __asm__("d_095dad24");

struct CSinkRequest {
    int m_0[4];
    int m_16;
};

struct CSinkMessage {
    int m_0[5];
    CSinkRequest m_20;
};

class CSinkName;

class CSinkNameResult {
public:
    unsigned char sink() const __asm__("FUN_08757884");
    int setSink(unsigned char sink) __asm__("FUN_087578a0");
    int setName(const CSinkName &name) __asm__("FUN_087578f8");
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CSinkNames {
public:
    int indexOf(const unsigned char &sink) const __asm__("FUN_0873b1cc");
    const CSinkName &at(int index) const __asm__("FUN_0873a968");
};

class CMmeDevImpl {
public:
    void onSinkNameGet(const CSinkMessage &message, CSinkNameResult &result) __asm__("FUN_0873b48c");

private:
    void sendError(CSinkNameResult &result, int code, int info, int target) __asm__("FUN_0873a610");

    int m_0[150];
    CSinkNames m_600;
};

void CMmeDevImpl::onSinkNameGet(const CSinkMessage &message, CSinkNameResult &result)
{
    CHBTrace trace(&sinkNameInfo);
    unsigned char sink = result.sink();
    int index = m_600.indexOf(sink);
    const CSinkRequest &request = message.m_20;
    if (index >= 0) {
        result.setSink(sink);
        result.setName(m_600.at(index));
        result.setTarget(request.m_16);
        result.send();
    } else {
        trace.info(invalidSinkText, sink);
        sendError(result, 6, 0, request.m_16);
    }
}
