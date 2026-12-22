/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV19CGWavePlayerDevImpl=0x095557b0 _ZN19CGWavePlayerDevImplD1Ev=0x0854aa10 _ZN19CGWavePlayerDevImplD0Ev=0x0854a838 _ZN17CGWaveStopMessageD1Ev=0x0808cdc0 _ZN13SReceiverListD1Ev=0x080728e0 _ZN20CGWavePlayerStateMapD1Ev=0x08548bc4 _ZN16CWaveJobIndexMapD1Ev=0x085488f8 _ZN16CWaveSynthesizerD1Ev=0x0854eb24 _ZN10CWaveSetUpD1Ev=0x0854ec64 _ZN15CWaveThreadPoolD1Ev=0x08c779a4 _ZN9CHBStringD1Ev=0x08077774 _ZN17CGWavePlayerTimerD1Ev=0x08548614 _ZN19CGWavePlayerServiceD1Ev=0x0854a7f8 _ZdlPv=0x0807e414 */
#include "CGWavePlayerDevImpl.h"

CGWavePlayerDevImpl::~CGWavePlayerDevImpl()
{
    m_srcActivity->removeObserver(&m_service);
    m_srcRouting->removeObserver(&m_service);
    m_synDataInfo->removeObserver(&m_service);
    m_waveSetUp->removeObserver(&m_service);
    m_wavePlay->removeObserver(&m_service);
    m_waveSynthesizer->removeObserver(&m_service);
    m_fblock->fblockIds()->removeObserver(&m_service);
    m_fblock->notification()->removeObserver(&m_service);
    m_fblock->deviceStatus()->removeObserver(&m_service);
    m_fblock->functionIds()->removeObserver(&m_service);
    m_fblock->notificationCheck()->removeObserver(&m_service);
    m_fblock->release(&m_service);
    for (int i = 0; i < m_states.count(); i++)
        delete m_states.at(i);
    m_states.clear();
    m_threadPool.stop();
    m_threadPool.join();
    delete m_player;
    m_stopMessage.clear();
}
