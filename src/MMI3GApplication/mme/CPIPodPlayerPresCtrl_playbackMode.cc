/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI13CPlaybackModeEixEi=0x0878541c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceUpdatePlaybackMode __asm__("d_09cf88a8");
extern const char sModeMismatch[] __asm__("s_095f0a84");
extern const char sMixOn[] __asm__("s_095f0af0");
extern const char sMixOff[] __asm__("s_095f0b14");
extern const char sRepeatDevice[] __asm__("s_095f0b38");
extern const char sRepeatFile[] __asm__("s_095f0b78");
extern const char sRepeatList[] __asm__("s_095f0ba8");

enum { RANDOM_OFF = 1, RANDOM_ON = 2 };
enum { REPEAT_DEVICE = 0, REPEAT_LIST = 1, REPEAT_FILE = 2 };

inline int randomMode(int mix)
{
    if (!mix)
        return RANDOM_OFF;
    return RANDOM_ON;
}

void CPIPodPlayerPresCtrl::updatePlaybackMode()
{
    if (m_model->m_228 != 2 || m_model->m_224 != 2 || m_model->currentPlaymode() < 0 ||
        m_model->currentPlaymode() >= m_model->m_modes.count())
        return;
    int mismatch = 0;
    const CPlaybackMode &mode = m_model->m_modes[m_model->currentPlaymode()];
    int random = randomMode(m_player->mixMode());
    if (random != mode.m_random) {
        mismatch |= 1;
        m_4b0 = 1;
        m_isShufflePending = 1;
    }
    if (m_model->m_playmode == 0) {
        if (m_player->repeatMode() != REPEAT_DEVICE)
            mismatch |= 2;
    } else if (m_player->repeatMode() == REPEAT_DEVICE) {
        mismatch |= 4;
    } else if (m_player->repeatMode() == REPEAT_FILE && mode.m_repeat != 1) {
        mismatch |= 8;
    } else if (m_player->repeatMode() != REPEAT_FILE && mode.m_repeat == 1) {
        mismatch |= 16;
    }
    if (mismatch > 0) {
        CHBTrace trace(&traceUpdatePlaybackMode);
        trace.warning(sModeMismatch, mismatch, m_player->mixMode(), m_player->repeatMode(), m_model->currentPlaymode());
        if (mode.m_random == RANDOM_ON) {
            trace.info(sMixOn);
            m_player->setRandom(1);
        } else {
            trace.info(sMixOff);
            m_player->setRandom(0);
        }
        if (m_model->m_playmode == 0) {
            trace.info(sRepeatDevice);
            m_player->setRepeat(REPEAT_DEVICE);
        } else if (mode.m_repeat == 1) {
            trace.info(sRepeatFile);
            m_player->setRepeat(REPEAT_FILE);
        } else {
            trace.info(sRepeatList);
            m_player->setRepeat(REPEAT_LIST);
        }
    }
}
