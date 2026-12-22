/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN15CWavePlayerStubC2Ev=0x091c60ec _ZN18CMostEventListenerC2Ev=0x080b44a4 _ZN22CAudioManagementClientC2Ev=0x08391a80 _ZN19CWavePlayerListenerC2Ev=0x089b7848 _ZTV19CWavePlayerPresCtrl=0x09719148 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CWavePlayerServiceC1ERK9CHBStringP19CWavePlayerListener=0x089b96bc _ZN23CWavePlayerRegistrationC1ERK9CHBStringP18CWavePlayerService=0x08523eb4 memcpy=0x08049910 _ZN19CWavePlayerPresCtrlC1ERK18CWavePlayerMapping=0x089b8f7c */
#include "CWavePlayerPresCtrl.h"

int getProcessId() __asm__("FUN_0807543c");
const char *const &getProcessName(const int &process) __asm__("FUN_08074a88");
CWavePlayerLogDevice *createWavePlayerDevice(unsigned char instance, CMostEventListener *listener, int flags) __asm__("FUN_089b8e70");
unsigned char wavePlayerSourceBlock() __asm__("FUN_0904fcac");

extern short noChannel __asm__("d_09d0885c");
extern const CHBTraceInfo constructorTrace __asm__("d_09d08964");
extern const CHBTraceInfo audioManagementTrace __asm__("d_09d08904");
extern const char s_audioManagement[] __asm__("s_0971975c");
extern const char s_created[] __asm__("s_09719774");
extern const char s_isNow[] __asm__("s_0971963c");
extern const char s_isNot[] __asm__("s_09719644");
extern const char s_available[] __asm__("s_0971964c");
extern const char s_registering[] __asm__("s_09719680");

CWavePlayerPresCtrl::CWavePlayerPresCtrl(const CWavePlayerMapping &mapping)
    : m_name(getProcessName(getProcessId())),
      m_instance(mapping.instance()),
      m_audioManagement(CSGAudioManagementProxy::attach(s_audioManagement)),
      m_device(createWavePlayerDevice(m_instance, this, 0)),
      m_state(0),
      m_channel(noChannel),
      m_wave(0),
      m_mapping(mapping),
      m_service(m_name, this),
      m_registration(m_name, &m_service),
      m_registered(0),
      m_started(0)
{
    CHBTrace trace(&constructorTrace);
    m_device->connect();
    m_device->addListener(this);
    m_audioManagement->request(0xc0000005, this);
    setSampleRate(m_mapping.sampleRate());
    if (trace.isEnabled(64))
        trace.debug(s_created, m_instance, sampleRate());
    setStatus(4);
}

void CWavePlayerPresCtrl::processAudioManagement()
{
    CHBTrace trace(&audioManagementTrace);
    int state = m_audioManagement->state();
    m_registered = m_audioManagement->registered();
    if (state == 2) {
        trace.info(s_available, m_registered ? s_isNow : s_isNot);
        if (m_registered == 1) {
            trace.info(s_registering);
            int count = m_mapping.count();
            for (int i = 0; i < count; i++)
                m_audioManagement->registerSource(m_mapping.at(i), wavePlayerSourceBlock(), m_device->instance(), 1);
            if (m_started) {
                setState(1);
                responseStatus(0);
            }
        } else {
            setState(0);
            m_channel = noChannel;
            m_wave = 0;
            responseStatus(4);
        }
    }
}
