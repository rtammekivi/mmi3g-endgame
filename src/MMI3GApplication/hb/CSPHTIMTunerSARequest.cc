/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN21CSPHTIMTunerSARequestC1Ev=0x0911289c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char saLock __asm__("d_09cf5e04");
extern const CHBTraceInfo requestTrace __asm__("d_09d7fe4c");
extern const char sourceFile[] __asm__("s_099cb4cc");
extern const char unknownRequest[] __asm__("s_099cbc9c");

struct SAMessageRange {
    int m_0[2];
};

struct SARequestStream {
    char m_0[36];
    short m_type;
    void readInt(int &value) __asm__("FUN_086fcf34");
    void readShort(short &value) __asm__("FUN_086fcf04");
    void readMessageRange(SAMessageRange &value) __asm__("FUN_09112ecc");
};

struct CSPHTIMTunerSARequest {
    CSPHTIMTunerSARequest();
    void send() __asm__("FUN_09113d8c");

    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_12;
    SAMessageRange m_16;
    int m_24;
};

class CSPHTIMTunerSA {
public:
    int onRequest(SARequestStream *stream) __asm__("FUN_09113dac");

private:
    short id() __asm__("FUN_086fcf76");
    const char *name() __asm__("FUN_086fcfd8");
};

int CSPHTIMTunerSA::onRequest(SARequestStream *stream)
{
    CHBTrace trace(&requestTrace);
    if (!stream)
        hbAssertFailed(889, sourceFile);
    short type = stream->m_type;
    CSPHTIMTunerSARequest request;
    CSPHTIMTunerSARequest *message = &request;
    message->m_0 = id();
    message->m_2 = type;
    if (type == 1000) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_8 = value;
        short value1;
        stream->readShort(value1);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_12 = value1;
    } else if (type == 1001) {
        stream->readMessageRange(request.m_16);
        if (lockStatus(&saLock) != -1)
            return 0;
    } else if (type == 1002) {
        int value;
        stream->readInt(value);
        if (lockStatus(&saLock) != -1)
            return 0;
        request.m_24 = value;
    } else {
        trace.error(unknownRequest, name(), type);
        return 0;
    }
    request.send();
    return 1;
}
