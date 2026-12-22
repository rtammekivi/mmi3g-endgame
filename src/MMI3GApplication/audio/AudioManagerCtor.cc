/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12AudioManagerC1EP16CStatusForwarderiP15CAudioResourcesP6CAmpLCP14CAudioSettings=0x08380284 _ZN18CGAudioManagerBaseC2Ei=0x0838cc9c _ZTV12AudioManager=0x094e14ec _ZN12CAudioVectorC1EP12AudioManager=0x0837e190 _ZN11CAudioMixerC1EP12AudioManagerP12CAudioVectorP6CAmpLCP15CAudioResourcesP14CAudioSettings=0x08378a84 _ZN23CAudioTransitionHandlerC1EP12CAudioVectorP11CAudioMixer=0x08386c0c */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09cd955c");
extern const char msgConstructor[] __asm__("s_094e15a4");
extern const char fileAudioManager[] __asm__("s_094e15c0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class AudioManager;
class CAmpLC;
class CAudioResources;
class CAudioSettings;
class CStatusForwarder;

class CAudioTable {
public:
    static CAudioTable *instance() __asm__("FUN_0837da6c");
};

class CAudioVector {
public:
    CAudioVector(AudioManager *manager);
    void initAudioVector() __asm__("FUN_0837f714");

private:
    int m_0[15];
};

class CAudioMixer {
public:
    CAudioMixer(AudioManager *manager, CAudioVector *vector, CAmpLC *ampLC, CAudioResources *resources,
                CAudioSettings *settings);

private:
    int m_0[128];
};

class CAudioTransitionHandler {
public:
    CAudioTransitionHandler(CAudioVector *vector, CAudioMixer *mixer);

private:
    int m_0[9];
};

class CGAudioManagerBase {
public:
    CGAudioManagerBase(int context);
    virtual ~CGAudioManagerBase();

private:
    int m_4[2];
};

class AudioManager : public CGAudioManagerBase {
public:
    AudioManager(CStatusForwarder *forwarder, int context, CAudioResources *resources, CAmpLC *ampLC,
                 CAudioSettings *settings);
    virtual ~AudioManager();

private:
    CAudioTable *m_table;
    CAudioVector *m_vector;
    CAudioMixer *m_mixer;
    int m_24;
    CStatusForwarder *m_forwarder;
    CAudioTransitionHandler *m_transitions;
};

AudioManager::AudioManager(CStatusForwarder *forwarder, int context, CAudioResources *resources, CAmpLC *ampLC,
                           CAudioSettings *settings)
    : CGAudioManagerBase(context), m_table(0), m_vector(0), m_mixer(0), m_24(0), m_forwarder(forwarder),
      m_transitions(0)
{
    CHBTrace trace(&traceConstructor);
    trace.info(msgConstructor);
    if (!m_forwarder)
        hbAssertFailed(94, fileAudioManager);
    if (!resources)
        hbAssertFailed(95, fileAudioManager);
    if (!ampLC)
        hbAssertFailed(96, fileAudioManager);
    if (!settings)
        hbAssertFailed(97, fileAudioManager);
    m_table = CAudioTable::instance();
    if (!m_table)
        hbAssertFailed(100, fileAudioManager);
    m_vector = new CAudioVector(this);
    if (!m_vector)
        hbAssertFailed(103, fileAudioManager);
    m_mixer = new CAudioMixer(this, m_vector, ampLC, resources, settings);
    if (!m_mixer)
        hbAssertFailed(106, fileAudioManager);
    m_transitions = new CAudioTransitionHandler(m_vector, m_mixer);
    if (!m_transitions)
        hbAssertFailed(109, fileAudioManager);
    m_vector->initAudioVector();
}
