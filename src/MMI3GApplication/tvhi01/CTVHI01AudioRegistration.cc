/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo traceSetConnected __asm__("d_09cdb93c");
extern const char registerSourceText[] __asm__("s_0950ff98");
extern const char notConnectedText[] __asm__("s_0950ffe0");

class CAudioManagementProxy {
public:
    void registerSource(const int &source, unsigned char block, unsigned char instance, int number) __asm__("FUN_08390948");
};

class CTVHI01Tuner {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int isConnected();
    virtual unsigned char getBlock();
    virtual unsigned char getInstance();
};

struct CTVHI01AudioRegistration {
    unsigned m_source;
    CTVHI01Tuner *m_tuner;
    CAudioManagementProxy *m_proxy;
};

class CTVHI01Connection {
public:
    void setConnected() __asm__("FUN_084268d8");

    char m_0[700];
    CTVHI01AudioRegistration m_audio;
};

static inline int isConnected(CTVHI01Tuner *tuner)
{
    if (tuner->isConnected())
        return 1;
    return 0;
}

static inline void registerSource(CTVHI01AudioRegistration &audio, int source)
{
    audio.m_proxy->registerSource(source, audio.m_tuner->getBlock(), audio.m_tuner->getInstance(), 1);
}

void CTVHI01Connection::setConnected()
{
    CHBTrace trace(&traceSetConnected);
    CTVHI01AudioRegistration &audio = m_audio;
    if (audio.m_proxy) {
        if (CTVHI01Tuner *tuner = audio.m_tuner) {
            if (isConnected(tuner)) {
                trace.info(registerSourceText);
                registerSource(audio, m_audio.m_source);
            } else {
                trace.info(notConnectedText);
            }
        }
    }
}
