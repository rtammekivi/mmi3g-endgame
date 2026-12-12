/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceChannelContext __asm__("d_09cd95cc");
extern const char msgInvalidChannel[] __asm__("s_094e2ffc");

struct CChannelControl {
    char m_0[12];
    int m_state;
};

struct CChannelSink {
    virtual void v0();
    virtual void v1();
    virtual bool triggerState(int kind);
    CChannelControl *m_control;
    char m_8[0xb4];
    int m_conn;
};

struct CChannelVolume {
    char m_0[10];
    unsigned char m_volume;
    char m_11[29];
};

class CAudioChannels {
public:
    unsigned short sinkOf(int conn) __asm__("FUN_083856e0");
    int state(int sink) __asm__("FUN_08385710");
    int volumeChannel(unsigned char channel) __asm__("FUN_08385734");
    void setVolume(unsigned char channel, int volume) __asm__("FUN_0838575a");
    bool triggerChannelState(int kind, int channel) __asm__("FUN_08385290");

private:
    char m_0[12];
    CChannelSink **m_sinks;
    CChannelVolume *m_volumes;
};

unsigned short CAudioChannels::sinkOf(int conn)
{
    unsigned short sink;
    for (sink = 12; sink != 0; sink--)
        if (m_sinks[sink]->m_conn == conn)
            break;
    return sink;
}

int CAudioChannels::state(int sink)
{
    int result = 12;
    if (sink != 0)
        if (sink <= 12)
            result = m_sinks[sink]->m_control->m_state;
    return result;
}

int CAudioChannels::volumeChannel(unsigned char channel)
{
    int result = 0;
    if (channel <= 8)
        result = m_volumes[channel].m_volume;
    return result;
}

void CAudioChannels::setVolume(unsigned char channel, int volume)
{
    if (channel <= 8)
        m_volumes[channel].m_volume = volume;
}

bool CAudioChannels::triggerChannelState(int kind, int channel)
{
    CHBTrace trace(&traceChannelContext);
    bool result = false;
    if (channel == 0) {
        for (int i = 1; i <= 12; i++)
            result |= m_sinks[i]->triggerState(kind);
    } else if (channel <= 12) {
        result = m_sinks[channel]->triggerState(kind);
        if (m_sinks[channel]->m_control->m_state == 0)
            m_sinks[channel]->m_conn = -1;
    } else {
        trace.error(msgInvalidChannel);
    }
    return result;
}
