/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCAudioChannel __asm__("d_09cd95c0");
extern const char msgResourceTimeout[] __asm__("s_094e369c");

struct CAudioSinkTable {
    void release(unsigned short sink) __asm__("FUN_0838927c");
};

struct CAudioSinkState {
    void update(int resource) __asm__("FUN_08382118");
};

struct CAudioContext {
    int m_0;
    CAudioSinkTable *m_sinks;
    CAudioSinkState *m_state;
    int resourceOf(unsigned short sink) __asm__("FUN_0838533c");
};

CAudioContext *audioContext() __asm__("FUN_08384cc8");

class CAudioChannel {
public:
    void ResourceTimeout() __asm__("FUN_08385f48");

private:
    char m_0[34];
    unsigned short m_sink;
};

void CAudioChannel::ResourceTimeout()
{
    CHBTrace trace(&traceCAudioChannel);
    trace.info(msgResourceTimeout, m_sink);
    CAudioContext *ctx = audioContext();
    CAudioSinkState *state = ctx->m_state;
    state->update(ctx->resourceOf(m_sink));
    ctx->m_sinks->release(m_sink);
}
