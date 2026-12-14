/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CAmpTriggerC1Eiii=0x08370368 _ZN11CAmpTriggerD1Ev=0x083703a0 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCTrigger __asm__("d_09cd9574");
extern const char msgSendTriggerMixer[] __asm__("s_094e2530");
extern const char msgSendMixerReady[] __asm__("s_094e254c");
extern const char msgSendAmplifierType[] __asm__("s_094e24e0");

struct CAmpTarget {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void send();
};

struct CAmpTrigger {
    CAmpTrigger(int kind, int b, int c);
    ~CAmpTrigger();
    int m_0[3];
};

CAmpTarget *ampTarget(CAmpTrigger *t) __asm__("FUN_0836a484");

class CAmpLC {
public:
    void sendTriggerMixer() __asm__("FUN_08382208");
    void sendMixerReady() __asm__("FUN_08382278");
    void sendAmplifierType(int type) __asm__("FUN_08382090");

private:
    void amplifierTypeSent() __asm__("FUN_08382020");
};

void CAmpLC::sendTriggerMixer()
{
    CHBTrace trace(&traceAmpLCTrigger);
    trace.info(msgSendTriggerMixer);
    CAmpTrigger trigger(1, 0, 0);
    ampTarget(&trigger)->send();
}

void CAmpLC::sendMixerReady()
{
    CHBTrace trace(&traceAmpLCTrigger);
    trace.info(msgSendMixerReady);
    CAmpTrigger trigger(4, 0, 0);
    ampTarget(&trigger)->send();
}

void CAmpLC::sendAmplifierType(int type)
{
    CHBTrace trace(&traceAmpLCTrigger);
    trace.info(msgSendAmplifierType, type);
    {
        CAmpTrigger trigger(38, (unsigned char)type, 0);
        ampTarget(&trigger)->send();
    }
    amplifierTypeSent();
}
