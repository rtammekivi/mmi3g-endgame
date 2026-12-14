/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioManager __asm__("d_09cd9674");
extern const char msgSuspiciousState[] __asm__("s_094e7038");
extern const char msgInvalidSourceSink[] __asm__("s_094e7088");

class CSGAudioManagement {
public:
    void sendCurrentEntertainmentSources(int src, int sink, int state, int cluster) __asm__("FUN_0838c234");
};

class CAudioMapper {
public:
    virtual void vf0();
    virtual int map(const int &conn, int *src, int *sink);
};

class AudioManager {
public:
    void sendCurrentEntertainmentSource(const int &conn, int state, int cluster) __asm__("FUN_0838d8b4");

    int m_0;
    CSGAudioManagement *m_sg;
    CAudioMapper *m_mapper;
};

void AudioManager::sendCurrentEntertainmentSource(const int &conn, int state, int cluster)
{
    CHBTrace t(&traceAudioManager);
    int src;
    int sink;
    if (conn == -1) {
        src = -2;
        sink = -2;
        if ((unsigned)(state - 2) <= 5)
            t.error(msgSuspiciousState);
    } else if (!m_mapper->map(conn, &src, &sink)) {
        t.error(msgInvalidSourceSink);
        return;
    }
    if (m_sg)
        m_sg->sendCurrentEntertainmentSources(src, sink, state, cluster);
}
