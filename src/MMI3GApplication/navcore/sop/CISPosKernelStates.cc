/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "CSopTask.h"

enum { FERRY_IDLE = 0, FERRY_ENTRY = 1, FERRY_ON_FERRY = 2, FERRY_WAITING = 3, FERRY_LEAVE = 4, OFF_ROAD = 2 };

extern const char s_carparkBegin[] __asm__("s_099172b8");
extern const char s_ferryEntry[] __asm__("s_099172cc");
extern const char s_onFerry[] __asm__("s_099172e0");
extern const char s_ferryLeave[] __asm__("s_099172f4");
extern const char s_ferryIdle[] __asm__("s_09917308");

const SKdvPoint *currentPosition() __asm__("FUN_08edf608");

static inline int isRestingArea(const SHypothesis *hypothesis)
{
    return isOnRoad(hypothesis) > 0 && roadOf(hypothesis)->link()->isRestingArea();
}

void CISPosKernel::updateCarpark()
{
    if (m_carparkMode) {
        if (!m_hypotheses->m_count)
            endCarpark();
    } else if (m_hypotheses->m_count) {
        SHypothesis *best = m_hypotheses->m_best[0];
        if (best && best->m_state == HYPOTHESIS_CARPARK) {
            m_carparkMode = 1;
            m_start = *currentPosition();
            for (SHypothesis *other = m_hypotheses->m_first; other; other = other->m_next)
                if (other != best)
                    restartHypothesis(other, s_carparkBegin, 0);
            m_hypotheses->removeDiscarded();
        }
    }
}

void CISPosKernel::updateRestingArea()
{
    if (m_restingArea) {
        for (int i = 0; i < m_hypotheses->m_count; i++) {
            SHypothesis *hypothesis = m_hypotheses->m_best[i];
            if (hypothesis && isRestingArea(hypothesis))
                return;
        }
        m_restingArea = 0;
    } else if (m_hypotheses->m_count) {
        SHypothesis *best = m_hypotheses->m_best[0];
        if (best && isRestingArea(best))
            m_restingArea = 1;
    }
}

void CISPosKernel::updateFerry()
{
    switch (m_ferryState) {
    case FERRY_IDLE:
        sopTask()->m_sensors.holdGps(1);
        m_ferryState = FERRY_ENTRY;
        posTrace(&tracePos, s_ferryEntry);
        break;
    case FERRY_ENTRY:
        if (m_roadState == OFF_ROAD || m_hypotheses->m_state != POSITION_FERRY) {
            m_ferryState = FERRY_ON_FERRY;
            posTrace(&tracePos, s_onFerry);
        }
        break;
    case FERRY_ON_FERRY:
    case FERRY_WAITING:
        if (!m_roadState) {
            sopTask()->m_sensors.holdGps(0);
            m_ferryState = FERRY_LEAVE;
            posTrace(&tracePos, s_ferryLeave);
        }
        break;
    case FERRY_LEAVE:
        if (m_hypotheses->m_state != POSITION_FERRY)
            posTrace(&tracePos, s_ferryIdle);
        m_ferryState = FERRY_IDLE;
        break;
    }
}

void CISPosKernel::checkFerry()
{
    if (m_ferryState || m_hypotheses->m_state == POSITION_FERRY) {
        updateFerry();
        m_isGpsReset = 0;
    } else if (!m_isGpsReset) {
        sopTask()->m_sensors.holdGps(0);
        m_isGpsReset = 1;
    }
}
