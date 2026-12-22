/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 */
#include "CPCDCPlayerPresCtrl.h"

extern const CHBTraceInfo traceTestPlaybackMode __asm__("d_09cf91e4");
extern const char msgReadjust[] __asm__("s_095fef24");
extern const char msgMappingFailed[] __asm__("s_095fef4c");

const CPlaybackMode &playbackModeAt(const CHBList<CPlaybackMode> &modes, int index) __asm__("FUN_0878560c");

void CPCDCPlayerPresCtrl::testPlaybackMode()
{
    CHBTrace trace(&traceTestPlaybackMode);
    if (m_player->m_120 == 2 && m_player->m_11c == 2 && m_model->m_228 == 2) {
        int playmode = m_model->currentPlaymode();
        CPlaybackMode current = playbackModeAt(m_model->modes(), playmode);
        CPlaybackMode actual;
        if (mapPlaybackMode(m_player->repeatMode(), m_player->mixMode(), actual) == 1) {
            if (current.m_random != actual.m_random || current.m_repeat != actual.m_repeat) {
                trace.info(msgReadjust, playmode);
                requestSetPlaybackMode(playmode);
            }
        } else {
            trace.warning(msgMappingFailed);
            requestSetPlaybackMode(playmode);
        }
    }
}
