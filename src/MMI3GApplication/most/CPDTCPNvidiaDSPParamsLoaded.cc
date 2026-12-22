/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo paramsInfo __asm__("d_09cf6a6c");
extern const char lengthText[] __asm__("d_095db744");
extern const char seedText[] __asm__("d_095db798");
extern const char verifiedText[] __asm__("d_095db7b8");
extern const char unverifiedText[] __asm__("d_095db7f0");
extern const char parameterText[] __asm__("d_095db83c");

class CHBMemoryStream {
public:
    CHBMemoryStream(const CHBMemoryStream &other);
    ~CHBMemoryStream();
    int size() const { return m_16; }
    CHBMemoryStream &operator>>(unsigned char &value) __asm__("FUN_0805e960");

private:
    int m_0[4];
    int m_16;
    int m_20;
};

class CNvidiaDSPMessage {
public:
    CHBMemoryStream data() const __asm__("FUN_0873cae4");
};

class CPDTCPCommunicationNvidiaDSP {
public:
    void onParamsLoaded(const CNvidiaDSPMessage &message) __asm__("FUN_0873cdf0");

private:
    int m_0[41];
    int m_loaded;
};

void CPDTCPCommunicationNvidiaDSP::onParamsLoaded(const CNvidiaDSPMessage &message)
{
    CHBTrace trace(&paramsInfo);
    unsigned char x;
    unsigned char y;
    CHBMemoryStream stream = message.data();
    if (stream.size() != 2)
        trace.error(lengthText, stream.size());
    stream >> x;
    stream >> y;
    if (x == 0 && y == 0) {
        trace.info(seedText);
        m_loaded |= 1;
    } else if (x == 1 && y <= 7) {
        trace.info(verifiedText, y + 1);
        if (y == 7)
            m_loaded |= 2;
    } else if (x == 2 && y <= 7) {
        trace.warning(unverifiedText, y + 1);
    } else {
        trace.error(parameterText, x, y);
    }
}
