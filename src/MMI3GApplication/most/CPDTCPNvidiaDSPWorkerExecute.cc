/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CNvidiaDSPInputC1Ev=0x0874156c _ZN15CNvidiaDSPInputD1Ev=0x0874158c */
#include "CHBTrace.h"

extern const CHBTraceInfo executeInfo __asm__("d_09cf6b58");
extern const char retryText[] __asm__("d_095ddca4");
extern const char openFailedText[] __asm__("d_095ddcd0");
extern const char receivedText[] __asm__("d_095ddd10");
extern const char timeoutText[] __asm__("d_095ddd44");
extern const char readErrorText[] __asm__("d_095ddd64");

struct CNvidiaDSPMessage {
    unsigned char length() const { return m_0 << 2; }

    unsigned char m_0;
};

class CNvidiaDSPInput {
public:
    CNvidiaDSPInput();
    ~CNvidiaDSPInput();
    int count() const { return m_count; }
    const CNvidiaDSPMessage &at(int index) const __asm__("FUN_087415ec");

private:
    int m_count;
    int m_4[67];
};

class CNvidiaChannel {
public:
    int isOpen() const __asm__("FUN_08739e38");
    int open() __asm__("FUN_08739e9c");
    int lastError() const __asm__("FUN_08739e5c");
    int read(CNvidiaDSPInput &input) __asm__("FUN_08739ecc");
};

class CNvidiaDSPEvent {
public:
    virtual ~CNvidiaDSPEvent();
    virtual void v2();
    virtual void dispatch();
};

CNvidiaDSPEvent *createEvent(const CNvidiaDSPMessage &message) __asm__("FUN_08741854");

class CPDTCPNvidiaDSPWorker {
public:
    int execute() __asm__("FUN_0874188c");

private:
    int m_0[11];
    CNvidiaChannel m_44;
};

int CPDTCPNvidiaDSPWorker::execute()
{
    int delay = 0;
    CHBTrace trace(&executeInfo);
    if (!m_44.isOpen()) {
        trace.info(retryText);
        if (!m_44.open()) {
            if (trace.isEnabled(64))
                trace.debug(openFailedText, m_44.lastError());
            return 2000;
        }
    }
    CNvidiaDSPInput input;
    int result = m_44.read(input);
    if (result > 0) {
        for (int i = 0; i < input.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(receivedText, input.at(i).length());
            createEvent(input.at(i))->dispatch();
        }
    } else if (result == 0) {
        trace.info(timeoutText);
    } else {
        if (m_44.lastError())
            trace.error(readErrorText, result, m_44.lastError());
        delay = 2000;
    }
    return delay;
}
