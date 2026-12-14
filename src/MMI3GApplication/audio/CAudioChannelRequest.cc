/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioChannel __asm__("d_09cd95c0");
extern const char msgRequestResource[] __asm__("s_094e36e4");
extern const char msgBuildsConnection[] __asm__("s_094e3728");

class CGResourcePrioManagerLC {
public:
    void requestResource(unsigned channel, unsigned char a, unsigned char b, unsigned char c, unsigned char d,
                         unsigned char e, unsigned char f) __asm__("FUN_08389100");
};

struct CAudioContext {
    int m_0;
    CGResourcePrioManagerLC *m_rpm;
};

CAudioContext *audioContext() __asm__("FUN_08384cc8");

class CAudioChannel {
public:
    void RequestResource() __asm__("FUN_08386030");

private:
    char m_0[12];
    int m_12;
    int m_16;
    unsigned short m_20;
    int m_24;
    int m_28;
    unsigned short m_32;
    unsigned short m_channel;
};

void CAudioChannel::RequestResource()
{
    CHBTrace t(&traceCAudioChannel);
    t.info(msgRequestResource, m_channel, m_12, m_16, m_20, m_24, m_28, m_32);
    t.info(msgBuildsConnection);
    CAudioContext *ctx = audioContext();
    ctx->m_rpm->requestResource(m_channel, m_12, m_16, m_20, m_24, m_28, m_32);
}
