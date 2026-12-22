/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __udivdi3_i4=0x0804c428 */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sPlayEnd[] __asm__("s_09557f14");
extern const char sIllegalSoundState[] __asm__("s_09557f74");
extern const char sNoSoundData[] __asm__("s_09557fbc");
extern const char sChangePlayEnd[] __asm__("s_09558048");
extern const char sIllegalState[] __asm__("s_09558094");
extern const char sIllegalFinalState[] __asm__("s_095580d8");

unsigned long long hbClockTime(int id) __asm__("FUN_080807f0");

void CHBGWavePlayer::initJobData(const CWaveSetUp &setUp)
{
    m_job.m_repeats = -1;
    m_job.m_hasRepeatCount = setUp.repeatCount() != 0;
    m_job.m_noPause = setUp.pauseTime() == 0;
    m_job.m_filled = 1;
    m_job.m_state = setUp.pauseTime() == 0 ? PLAY_LOOP_BEGIN : PLAY_ONCE;
    m_job.m_previousState = PLAY_INIT;
    m_job.m_played = 0;
    m_job.m_total = m_once.m_size;
    m_job.m_stopped = 0;
    m_job.m_synthesized = setUp.index() == INDEX_SYNTHESIZER;
    if (m_job.m_synthesized) {
        m_job.m_continuous = 0;
        m_job.m_state = PLAY_LOOP_BODY;
    } else {
        m_job.m_continuous = 1;
    }
    if (!m_job.m_noPause || m_job.m_hasRepeatCount == 1 || !m_job.m_synthesized)
        createSilence(setUp.pauseTime());
}

int CHBGWavePlayer::loadSoundData(int index)
{
    CHBTrace trace(&traceJob);
    m_limits.m_continuous = fillContinous(index);
    return fillStream(index, &m_once);
}

bool CHBGWavePlayer::isPlayable(unsigned long long start, const CWaveSetUp &setUp)
{
    bool playable = false;
    if (!m_job.m_stopped) {
        unsigned elapsed = (hbClockTime(0) - start) / 1000000;
        if ((unsigned)m_watchdog.m_timeout / 4 > elapsed) {
            int more;
            if (m_job.m_hasRepeatCount)
                more = m_job.m_hasRepeatCount;
            else
                more = m_job.m_played < m_job.m_total;
            if (more || m_job.m_noPause || m_job.m_synthesized) {
                if (m_job.m_filled) {
                    if (m_job.m_repeats < setUp.repeatCount()) {
                        if (m_job.m_state != PLAY_END)
                            playable = true;
                    } else if (m_job.m_state == PLAY_SILENCE) {
                        m_job.m_state = PLAY_END;
                    } else {
                        playable = true;
                    }
                } else {
                    m_job.m_state = PLAY_END;
                }
            }
        }
    }
    return playable;
}

void CHBGWavePlayer::setSoundDataByState()
{
    CHBTrace trace(&traceJob);
    if (m_job.m_previousState != m_job.m_state) {
        CHBWaveStream *stream = m_job.getSoundData();
        if (stream->m_size)
            stream->rewind();
        switch (m_job.m_state) {
        case PLAY_SILENCE:
            m_job.setSoundData(&m_silence);
            break;
        case PLAY_ONCE:
            m_job.setSoundData(&m_once);
            break;
        case PLAY_LOOP_BEGIN:
            m_job.setSoundData(&m_loopBegin);
            break;
        case PLAY_LOOP_BODY:
            m_job.setSoundData(&m_loopBody);
            break;
        case PLAY_LOOP_END:
            if (!m_job.m_synthesized)
                m_job.setSoundData(&m_loopEnd);
            break;
        case PLAY_END:
            m_job.setSoundData(&m_silence);
            trace.error(sPlayEnd, m_instanceId);
            break;
        default:
            m_job.setSoundData(&m_silence);
            trace.error(sIllegalSoundState, m_instanceId);
            break;
        }
        m_job.m_total = m_job.getSoundData()->m_size;
        m_job.m_played = -m_job.m_filled;
        m_job.m_previousState = m_job.m_state;
    }
    if (!m_job.getSoundData()->m_size) {
        trace.error(sNoSoundData, m_instanceId);
        m_job.setSoundData(&m_silence);
    }
}

void CHBGWavePlayer::changeState(CWaveSetUp &setUp)
{
    CHBTrace trace(&traceJob);
    if (!m_job.m_stopped) {
        getSetUp(setUp);
        m_job.m_noPause = setUp.pauseTime() == 0;
        int repeatCount = setUp.repeatCount();
        m_job.m_hasRepeatCount = repeatCount != 0;
        switch (m_job.m_state) {
        case PLAY_SILENCE:
            if (setUp.pauseTime() != m_silenceTime)
                createSilence(setUp.pauseTime());
            if (m_job.m_noPause) {
                m_job.m_state = PLAY_LOOP_BEGIN;
            } else if (m_job.m_hasRepeatCount == 1) {
                if (m_job.m_repeats < repeatCount)
                    m_job.m_state = PLAY_ONCE;
                else
                    m_job.m_state = PLAY_END;
            } else {
                m_job.m_state = PLAY_END;
            }
            break;
        case PLAY_ONCE:
            if (setUp.pauseTime() != m_silenceTime)
                createSilence(setUp.pauseTime());
            if (m_job.m_noPause) {
                m_job.m_state = PLAY_LOOP_BEGIN;
            } else if (m_job.m_hasRepeatCount && m_job.m_repeats < repeatCount) {
                m_job.m_state = PLAY_SILENCE;
                if (repeatCount != 0xffff && m_job.m_hasRepeatCount == 1)
                    m_job.m_repeats++;
                else
                    m_job.m_repeats = m_job.m_repeats < 0 ? 0 : m_job.m_repeats;
            } else {
                m_job.m_state = PLAY_END;
            }
            break;
        case PLAY_LOOP_BEGIN:
            if (m_job.m_noPause == 1)
                m_job.m_state = PLAY_LOOP_BODY;
            else
                m_job.m_state = PLAY_LOOP_END;
            break;
        case PLAY_LOOP_BODY:
            if (!m_job.m_synthesized) {
                if (m_job.m_noPause != 1) {
                    m_job.m_state = PLAY_LOOP_END;
                } else {
                    if (m_job.getSoundData()->m_size)
                        m_job.getSoundData()->rewind();
                }
            } else {
                if (m_job.getSoundData()->m_size)
                    m_job.getSoundData()->rewind();
            }
            break;
        case PLAY_LOOP_END:
            if (setUp.pauseTime() != m_silenceTime)
                createSilence(setUp.pauseTime());
            if (m_job.m_noPause == 1)
                m_job.m_state = PLAY_LOOP_BEGIN;
            else
                m_job.m_state = PLAY_SILENCE;
            break;
        case PLAY_END:
            trace.error(sChangePlayEnd, m_instanceId);
            break;
        default:
            trace.error(sIllegalState, m_instanceId, m_job.m_state);
            break;
        }
    } else {
        switch (m_job.m_state) {
        case PLAY_ONCE:
            m_job.m_state = PLAY_END;
            break;
        case PLAY_SILENCE:
            m_job.m_state = PLAY_END;
            break;
        case PLAY_LOOP_BEGIN:
            m_job.m_state = PLAY_LOOP_END;
            break;
        case PLAY_LOOP_BODY:
            m_job.m_state = PLAY_LOOP_END;
            break;
        case PLAY_LOOP_END:
            m_job.m_state = PLAY_END;
            break;
        default:
            trace.error(sIllegalFinalState, m_instanceId, m_job.m_state);
            break;
        }
    }
}
