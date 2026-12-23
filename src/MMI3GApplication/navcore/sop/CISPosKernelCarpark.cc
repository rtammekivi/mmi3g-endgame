/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-fabsf -fno-cse-follow-jumps */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSopTask.h"

enum { HYPOTHESIS_ROAD = 52, MAX_CARPARKS = 5, MAX_CARPARK_ERROR = 70, FAR_AWAY = 9999 };

extern const char s_manageCarpark[] __asm__("s_099172a8");

const SPosMotion *currentMotion() __asm__("FUN_08edf5e4");
const SKdvPoint *currentPosition() __asm__("FUN_08edf608");
int coordDistance(const SKdvPoint *first, const SKdvPoint *second) __asm__("FUN_08eec310");

void CISPosKernel::findCarparkExit()
{
    int count = 0;
    if (!m_carparkMode)
        return;
    m_distance = FAR_AWAY;
    SHypothesis *road = 0;
    int i;
    for (i = 0; i < m_hypotheses->m_count; i++) {
        SHypothesis *hypothesis = m_hypotheses->m_best[i];
        if (!hypothesis)
            continue;
        if (hypothesis->m_state == HYPOTHESIS_CARPARK) {
            if (++count > MAX_CARPARKS) {
                restartHypothesis(hypothesis, s_manageCarpark, 0);
            } else {
                int distance = coordDistance(&hypothesis->m_mapPoint, currentPosition());
                if (distance < m_distance)
                    m_distance = distance;
            }
        }
        if (hypothesis->m_state == HYPOTHESIS_ROAD) {
            if (!road)
                road = hypothesis;
        }
    }
    if (count > MAX_CARPARKS)
        m_hypotheses->removeDiscarded();
    if (!m_hypotheses->m_count || !m_hypotheses->m_best[0]) {
        endCarpark();
        return;
    }
    int isLeft = 0;
    if (!count)
        isLeft = 1;
    if (road) {
        if (m_distance > MAX_CARPARK_ERROR)
            isLeft = 1;
        if (road->m_error > MAX_CARPARK_ERROR)
            isLeft = 1;
        if (currentMotion()->m_height > 30.0f)
            isLeft = 1;
    }
    if (isLeft) {
        for (SHypothesis *hypothesis = m_hypotheses->m_first; hypothesis; hypothesis = hypothesis->m_next)
            if (hypothesis->m_state == HYPOTHESIS_CARPARK)
                restartHypothesis(hypothesis, s_manageCarpark, 0);
        m_hypotheses->removeDiscarded();
    }
    for (i = 0; i < m_hypotheses->m_count; i++) {
        SHypothesis *hypothesis = m_hypotheses->m_best[i];
        if (hypothesis && hypothesis->m_state == HYPOTHESIS_CARPARK)
            return;
    }
    endCarpark();
}
