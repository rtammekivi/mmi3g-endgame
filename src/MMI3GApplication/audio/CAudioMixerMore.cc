/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CAmpLC {
public:
    void sendTriggerMixer() __asm__("FUN_08382208");
    void stopMissingFadeInTimer() __asm__("FUN_0836f5b8");
};

const char *connectionName(const int &connection) __asm__("FUN_0837627c");

extern const CHBTraceInfo traceCAudioMixer __asm__("d_09cd94f0");
extern const CHBTraceInfo traceMissingFadeInDetectionStop __asm__("d_09cd94fc");
extern const char msgStatusSubwoofer[] __asm__("s_094a5b14");
extern const char msgFadeInTimerStopped[] __asm__("s_094a53cc");
extern const char msgDeactivateRejected[] __asm__("s_094a4ec8");
extern const char msgDeactivateError[] __asm__("s_094a4f0c");
extern const char msgStopSink[] __asm__("s_094a4f58");
extern const char msgStopSinkError[] __asm__("s_094a4f78");

struct CAudioChannels {
    int request(int kind, unsigned char sink) __asm__("FUN_08385290");
};

struct CAudioVectorBase {
    void stop(void *entry) __asm__("FUN_0837f1bc");
};

struct CMixerSinkEntry {
    char m_0[36];
};

class CAudioMixer {
public:
    void StatusSubwoofer() __asm__("FUN_0837a510");
    void missingFadeInDetectionStop() __asm__("FUN_08379798");
    void deactivateSink(const unsigned char &sink) __asm__("FUN_08378ccc");
    void stopSink(const unsigned char &sink) __asm__("FUN_08378d40");

private:
    CMixerSinkEntry m_sinks[12];
    char m_pad0[0x1c4 - 12 * 36];
    int m_subwoofer;
    char m_pad1[0x14];
    int m_fadeInConnection;
    char m_pad2[0x10];
    CAudioVectorBase *m_vector;
    CAudioChannels *m_channels;
    CAmpLC *m_ampLC;
};

void CAudioMixer::StatusSubwoofer()
{
    CHBTrace trace(&traceCAudioMixer);
    trace.info(msgStatusSubwoofer);
    m_subwoofer = 0;
    m_ampLC->sendTriggerMixer();
}

void CAudioMixer::missingFadeInDetectionStop()
{
    CHBTrace trace(&traceMissingFadeInDetectionStop);
    if (m_fadeInConnection != -1) {
        if (trace.isEnabled(64))
            trace.debug(msgFadeInTimerStopped, connectionName(m_fadeInConnection));
        m_ampLC->stopMissingFadeInTimer();
        m_fadeInConnection = -1;
    }
}

void CAudioMixer::deactivateSink(const unsigned char &sink)
{
    CHBTrace trace(&traceMissingFadeInDetectionStop);
    if (m_channels->request(22, sink) == 1)
        trace.info(msgDeactivateRejected, sink);
    else
        trace.info(msgDeactivateError, sink);
}

void CAudioMixer::stopSink(const unsigned char &sink)
{
    CHBTrace trace(&traceMissingFadeInDetectionStop);
    if (m_channels->request(21, sink) == 1) {
        trace.info(msgStopSink, sink);
        m_vector->stop(&m_sinks[sink - 1]);
    } else {
        trace.info(msgStopSinkError, sink);
    }
}
