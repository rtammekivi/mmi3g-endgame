/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CChannelControl {
    char m_0[12];
    int m_state;
};

struct CChannelSink {
    char m_0[4];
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
