/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV19CGWavePlayerDevImpl=0x095557b0 _ZN19CGWavePlayerDevImplC1EiR13CHBWaveConfig=0x0854aca4 _ZN19CGWavePlayerServiceC1EP19CGWavePlayerDevImpli=0x0854abe4 _ZN17CGWavePlayerTimerC1EP19CGWavePlayerDevImpl=0x08548688 _ZN15CWaveThreadPoolC1EPKci=0x08c77d14 _ZN10CWaveSetUpC1Ev=0x0854ebf4 _ZN16CWaveSynthesizerC1Ev=0x0854ead4 _ZN16CWaveJobIndexMapC1Ev=0x08548b10 _ZN20CGWavePlayerStateMapC1Ei=0x08548c20 _ZN13SReceiverListC1Ev=0x08099b5c _ZN22CGWavePlayerErrorStateC1Ev=0x0854b410 _ZN24CGWavePlayerStateMachineC1EP17CGWavePlayerState=0x085516bc _ZN16CMOSTStopMessageC2Ev=0x0808cd14 */
#include "CGWavePlayerDevImpl.h"
#include "CHBTrace.h"

enum { STATE_STOPPED = 12, STATE_NONE = 21, STATE_COUNT = 22 };
enum { OPTYPE_ERROR = 11 };

extern const CHBTraceInfo traceDevice __asm__("d_09cdfe84");
extern const char sourceFile[] __asm__("s_095557e8");
extern const char s_instance[] __asm__("s_09556cec");
extern const char s_names[] __asm__("s_09556d28");
extern const char s_noHardware[] __asm__("s_09556d78");
extern const char s_noStates[] __asm__("s_09556db8");
extern const char s_noStateEngine[] __asm__("s_09556e28");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CGWavePlayerFBlock *getWavePlayerFblock(unsigned instance, CGWavePlayerService *service, int reserved) __asm__("FUN_08548728");

CGWavePlayerDevImpl::CGWavePlayerDevImpl(int instanceId, CHBWaveConfig &config)
    : m_service(self(), config.buffers()), m_fblock(getWavePlayerFblock(instanceId, &m_service, 0)),
      m_config(&config), m_timer(self()), m_srcActivity(m_fblock->srcActivity()),
      m_srcRouting(m_fblock->srcRouting()), m_synDataInfo(m_fblock->synDataInfo()),
      m_waveSetUp(m_fblock->waveSetUp()), m_wavePlay(m_fblock->wavePlay()),
      m_waveSynthesizer(m_fblock->waveSynthesizer()), m_name(m_config->resource()), m_pendingReceiver(-1),
      m_player(0), m_threadPool(m_config->threadName().c_str(), 0), m_states(STATE_COUNT),
      m_stateMachine(&m_errorState), m_nextState(STATE_NONE), m_requestedState(STATE_NONE), m_playState(0),
      m_enabled(1), m_allocated(0), m_retries(0), m_instanceId(instanceId)
{
    CHBTrace trace(&traceDevice);
    m_srcActivity->addObserver(&m_service);
    m_srcRouting->addObserver(&m_service);
    m_synDataInfo->addObserver(&m_service);
    m_waveSetUp->addObserver(&m_service);
    m_wavePlay->addObserver(&m_service);
    m_waveSynthesizer->addObserver(&m_service);
    buildMOSTStopMsg();
    m_player = createPlayer();
    trace.info(s_instance, m_instanceId);
    trace.info(s_names, m_config->resource().c_str(), m_config->threadName().c_str());
    if (initStates() == 1) {
        m_stateMachine = CGWavePlayerStateMachine(getState(STATE_STOPPED));
        if (!m_player) {
            hbAssertFailed(240, sourceFile);
            m_synDataInfo->setOpType(OPTYPE_ERROR);
            trace.error(s_noHardware);
        } else {
            m_synDataInfo->setSecond(1);
            m_synDataInfo->setFirst(0);
            sendMOSTPlayState(STATE_STOPPED);
        }
    } else {
        hbAssertFailed(237, sourceFile);
        trace.error(s_noStates, m_instanceId);
    }
    if (m_stateMachine.current()->id() == STATE_HW_ERROR) {
        hbAssertFailed(256, sourceFile);
        trace.error(s_noStateEngine, m_instanceId);
    }
    m_synDataInfo->send();
    m_nextSynthesizer = m_synthesizer;
    m_nextSynthesizer.setSamplerate(0);
}
