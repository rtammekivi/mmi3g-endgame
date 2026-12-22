/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CHBGWavePlayer=0x095571e8 _ZN14CHBGWavePlayerC1EP10CWaveSetUpP13CHBWaveConfig=0x0854dbe0 _ZN14CHBGWavePlayerD1Ev=0x0854db04 _ZN14CHBGWavePlayerD0Ev=0x0854da20 _ZN17CHBWavePlayerBaseC2Ev=0x0854b89c _ZN17CHBWavePlayerBaseD2Ev=0x0854b8b4 _ZN16CWaveSynthesizerC1Ev=0x0854ead4 _ZN16CWaveSynthesizerD1Ev=0x0854eb24 _ZN11SWaveLimitsC1Ev=0x0854bc54 _ZN11SWaveLimitsD1Ev=0x0854bc84 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBMutexD1Ev=0x080847ec _ZN13CHBWaveStreamC1Ev=0x0854ec98 _ZN13CHBWaveStreamD1Ev=0x0854ecd4 _ZN13CHBWPLJobDataC1Ev=0x0854b9f0 _ZN13CHBWPLJobDataD1Ev=0x0854ba38 _ZN11CHBByteListC1Ev=0x08085636 _ZN11CHBByteListD1Ev=0x0808588c _ZdlPv=0x0807e414 */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");

void hbFree(void *p, unsigned size) __asm__("FUN_0807e428");

CHBGWavePlayer::CHBGWavePlayer(CWaveSetUp *setUp, CHBWaveConfig *config)
    : m_flush(0), m_abort(0), m_finished(0), m_setUp(setUp), m_continuous(0), m_setUpMutex(1, 0), m_deviceMutex(1, 0),
      m_threadMutex(1, 0), m_config(config), m_silenceTime(0), m_instanceId(m_config->instanceId()),
      m_threadId(noThread), m_index(-1), m_watchdogEnabled(m_config->watchdogEnabled()), m_watchdogTimeout(5000), m_scratch(0)
{
    CHBTrace trace(&traceJob);
    m_pcm = 0;
    m_mixer = 0;
    m_buffer = 0;
    m_bufferSize = 0;
    m_fragmentSize = 0;
    m_open = 0;
}

CHBGWavePlayer::~CHBGWavePlayer()
{
    clearThreadId();
    if (m_buffer) {
        hbFree(m_buffer, m_bufferSize);
        m_buffer = 0;
        m_bufferSize = 0;
    }
}
