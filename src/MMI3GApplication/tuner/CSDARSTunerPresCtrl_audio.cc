/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTunerPresCtrl.h"

void CSDARSTunerPresCtrl::processAudioManagementEvent(const CNotificationEvent &event)
{
    if (event.m_id == 0xc0000005) {
        registerAudioSources();
    } else if (event.m_id == 0x80000000) {
        if (m_audioPending == 1) {
            int state;
            const int &source = m_audioManagement->connectionSource(state);
            if (state == 2 && source == 16)
                m_audioManagement->responseConnection(16, 0);
            m_audioPending = 0;
        }
    }
}

extern const CHBTraceInfo traceRegisterAudioSources __asm__("d_09d04fc4");
extern const char msgRegisterAudioSources[] __asm__("s_096e7d38");
extern const char textNot[] __asm__("s_096e7d2c");
extern const char textEmpty[] __asm__("s_096e7d34");

void CSDARSTunerPresCtrl::registerAudioSources()
{
    CHBTrace trace(&traceRegisterAudioSources);
    int state;
    int available = m_audioManagement->audioAvailable(state);
    if (state == 2)
        m_audioAvailable = available;
    trace.info(msgRegisterAudioSources, !m_audioAvailable ? textNot : textEmpty, !m_deviceConnected ? textNot : textEmpty);
    if (m_audioAvailable == 1 && m_deviceConnected == 1)
        m_audioManagement->registerSource(16, CSDARSTunerFBlock::id(), m_tuner->instance(), 1);
}
