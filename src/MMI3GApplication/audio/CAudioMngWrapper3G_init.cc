/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN12AudioManagerC1EP18CAudioMngWrapper3GiP15CAudioResourcesP6CAmpLCP14CAudioSettings=0x08380284 */
#include "CHBTrace.h"

void *operator new(unsigned int size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceAudioMngWrapper __asm__("d_09cd9120");
extern const char msgAmplifierChanged[] __asm__("s_094946c0");
extern const char msgGenerateAudioManager[] __asm__("s_094946f8");
extern const char sAudioMngWrapperFile[] __asm__("s_09494730");
extern const char msgStillAudioManager[] __asm__("s_09494748");
extern const char msgAmplifierNotAvailable[] __asm__("s_09494784");

class CAudioMngWrapper3G;
class CAudioResources;
class CAudioSettings;
class CAmpLC;

class AudioManager {
public:
    AudioManager(CAudioMngWrapper3G *wrapper, int context, CAudioResources *resources, CAmpLC *ampLC,
                 CAudioSettings *settings);

private:
    int m_0[9];
};

extern AudioManager *audioManager __asm__("d_09a3352c");

class CAmpLCProvider {
public:
    CAmpLC *ampLC() __asm__("FUN_0836d6b0");
};

class CAudioMngDevCtrl {
public:
    void setAudioManager(AudioManager *manager) __asm__("FUN_0836622c");
};

class CAudioMngWrapper3G {
public:
    void init() __asm__("FUN_08365484");

private:
    int m_0[6];
    AudioManager *m_audioManager;
    int m_context;
    CAudioMngDevCtrl *m_devCtrl;
    int m_36;
    CAudioSettings *m_settings;
    CAudioResources *m_resources;
    CAmpLCProvider *m_provider;
    CAmpLC *m_ampLC;
};

void CAudioMngWrapper3G::init()
{
    CHBTrace trace(&traceAudioMngWrapper);
    if (m_provider) {
        CAmpLC *previous = m_ampLC;
        m_ampLC = m_provider->ampLC();
        int changed = m_ampLC != previous;
        int had = previous != 0;
        if (changed & had)
            trace.warning(msgAmplifierChanged);
    }
    if (m_ampLC) {
        if (!m_audioManager) {
            trace.info(msgGenerateAudioManager);
            m_audioManager = new AudioManager(this, m_context, m_resources, m_ampLC, m_settings);
            if (!m_audioManager)
                hbAssertFailed(144, sAudioMngWrapperFile);
            m_devCtrl->setAudioManager(m_audioManager);
            audioManager = m_audioManager;
        } else {
            trace.info(msgStillAudioManager);
        }
    } else {
        trace.warning(msgAmplifierNotAvailable);
    }
}
