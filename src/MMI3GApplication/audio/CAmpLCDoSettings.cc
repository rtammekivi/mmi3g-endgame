/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgInvalidSink[] __asm__("s_094e25a8");
extern const char msgSetBass[] __asm__("s_094e25d4");
extern const char msgSetTreble[] __asm__("s_094e25f8");
extern const char msgSetMixerLevel[] __asm__("s_094e261c");
extern const char msgSetInputGain[] __asm__("s_094e2650");
extern const char msgSetCutOffFreq[] __asm__("s_094e2678");
extern const char msgSetVolume[] __asm__("s_094e26a0");
extern const char msgSettingsDone[] __asm__("s_094e26c4");

struct CAmpTargetBass {
    int set(signed char value) __asm__("FUN_08382410");
    int update() __asm__("FUN_08370db8");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpTargetTreble {
    int set(signed char value) __asm__("FUN_08382468");
    int update() __asm__("FUN_083710cc");
    int finish(int mode) __asm__("FUN_08c5b6ac");
};

struct CAmpTargetInputGain {
    int set(int sink, signed char value) __asm__("FUN_083824c0");
    int update() __asm__("FUN_0837110c");
    int finish(int mode, int sink) __asm__("FUN_08c634ec");
};

struct CAmpTargetMixerLevel {
    int setLevel(int sink, signed char value) __asm__("FUN_08382524");
    int setBalance(int sink, signed char value) __asm__("FUN_0838259c");
    int setFader(int sink, signed char value) __asm__("FUN_08382618");
    int update() __asm__("FUN_08371164");
    int finish(int mode, int sink, int all) __asm__("FUN_08c61de4");
};

struct CAmpTargetCutOff {
    int set(int index, unsigned char value) __asm__("FUN_08382cf4");
    int update() __asm__("FUN_08374210");
    int finish(int mode, int sink) __asm__("FUN_08c634ec");
};

struct CAmpTargetVolume {
    int setSink(unsigned char sink) __asm__("FUN_08382694");
    int setVolume(unsigned char volume) __asm__("FUN_083826e4");
    int update() __asm__("FUN_08371530");
    int finish(int mode) __asm__("FUN_08c5ae20");
};

struct CAmpMixer {
    void settingsDone(const unsigned short &sink, const unsigned short &mask, const unsigned char &a,
                      const unsigned char &b, const unsigned char &c, const unsigned char &d, const unsigned char &e,
                      const unsigned char &f, const unsigned char &g, const unsigned char &h) __asm__("FUN_0837a880");
};

struct CAmpSendTargets {
    int m_0;
    CAmpMixer *m_mixer;
    char m_8[16];
    CAmpTargetBass *m_bass;
    CAmpTargetTreble *m_treble;
    CAmpTargetInputGain *m_inputGain;
    CAmpTargetMixerLevel *m_mixerLevel;
    int m_40;
    CAmpTargetVolume *m_volume;
    char m_48[12];
};

struct CAmpSendTargets2 {
    char m_0[36];
    CAmpTargetCutOff *m_cutOff;
    char m_40[8];
};

class CAmpLC {
public:
    int doSettings() __asm__("FUN_08382d58");

private:
    char m_pad[64];
    CAmpSendTargets m_targets;
    CAmpSendTargets2 m_targets2;
    unsigned short m_sink;
    unsigned short m_mask;
    short m_volume;
    short m_bass;
    short m_treble;
    short m_balance;
    short m_fader;
    short m_loudness;
    short m_cutOffFreq;
    int m_volumeChanged;
    int m_bassChanged;
    int m_trebleChanged;
    int m_balanceChanged;
    int m_faderChanged;
    int m_loudnessChanged;
    int m_cutOffFreqChanged;
    char m_dc[40];
    int m_volumePending;
};

int CAmpLC::doSettings()
{
    CHBTrace t(&traceAmpLCSend);
    if (m_sink < 1 || m_sink > 8) {
        t.error(msgInvalidSink, m_sink);
        return 0;
    }
    if (m_bassChanged) {
        t.info(msgSetBass, m_bass);
        m_targets.m_bass->set(m_bass);
        m_targets.m_bass->update();
        m_targets.m_bass->finish(2);
        return 1;
    }
    if (m_trebleChanged) {
        t.info(msgSetTreble, m_treble);
        m_targets.m_treble->set(m_treble);
        m_targets.m_treble->update();
        m_targets.m_treble->finish(2);
        return 1;
    }
    if (m_balanceChanged || m_faderChanged) {
        m_targets.m_mixerLevel->setLevel(m_sink - 1, -128);
        m_targets.m_mixerLevel->setBalance(m_sink - 1, m_balance);
        m_targets.m_mixerLevel->setFader(m_sink - 1, m_fader);
        m_targets.m_mixerLevel->update();
        t.info(msgSetMixerLevel, m_sink);
        m_targets.m_mixerLevel->finish(2, m_sink - 1, -1);
        return 1;
    }
    if (m_loudnessChanged) {
        t.info(msgSetInputGain, m_loudness);
        m_targets.m_inputGain->set(m_sink - 1, m_loudness);
        m_targets.m_inputGain->update();
        m_targets.m_inputGain->finish(2, m_sink - 1);
        return 1;
    }
    if (m_cutOffFreqChanged) {
        t.info(msgSetCutOffFreq, m_cutOffFreq);
        m_targets2.m_cutOff->set(0, m_cutOffFreq);
        m_targets2.m_cutOff->update();
        m_targets2.m_cutOff->finish(2, 0);
        return 1;
    }
    if (m_volumeChanged) {
        t.info(msgSetVolume, m_volume);
        m_volumePending = 1;
        m_targets.m_volume->setSink(m_sink);
        m_targets.m_volume->setVolume(m_volume);
        m_targets.m_volume->update();
        m_targets.m_volume->finish(2);
        return 1;
    }
    t.info(msgSettingsDone);
    if (m_targets.m_mixer)
        m_targets.m_mixer->settingsDone(m_sink, m_mask, 0, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}
