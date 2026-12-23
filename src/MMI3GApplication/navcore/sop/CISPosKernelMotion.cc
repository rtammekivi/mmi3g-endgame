/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-fabsf */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c fabsf=0x08049f68 __fpscr_values=0x09a61230 */
#include "CSopTask.h"

enum { HYPOTHESIS_ROAD = 52, HYPOTHESIS_OFF_ROAD = 53, HYPOTHESIS_START = 58, NO_HEADING = -1 };
enum { MAX_CARPARKS = 5, MAX_CARPARK_ERROR = 70, FAR_AWAY = 9999 };

extern const SKdvPoint noPoint __asm__("d_0943586c");

const SPosMotion *currentMotion() __asm__("FUN_08edf5e4");
const SKdvPoint *currentPosition() __asm__("FUN_08edf608");
int airDistance(const SKdvPoint *from, const SKdvPoint *to) __asm__("FUN_0827c6ac");
extern "C" float fabsf(float value);

static inline int isSettled(const SHypothesis *hypothesis)
{
    switch (hypothesis->m_state) {
    case HYPOTHESIS_ROAD:
    case HYPOTHESIS_OFF_ROAD:
    case HYPOTHESIS_START:
        return 1;
    }
    return 0;
}

static inline void setPosition(short heading, const SKdvPoint *point, int isKept)
{
    sopTask()->m_sensors.setPosition(point, isKept, heading);
}

void CISPosKernel::waitForRoad(int time)
{
    m_waitTime += time;
    if (fabsf(currentMotion()->m_speed) > 10.0f) {
        if (!m_hypotheses->m_count || !m_hypotheses->m_best[0]
            || roadOf(m_hypotheses->m_best[0])->link()->isStartOnly())
            m_waitTime = 0;
    }
}

void CISPosKernel::setGpsPosition()
{
    if (m_roadState || m_carparkMode || isOnFerry() || !m_unknown8)
        return;
    if (m_hypotheses->m_groups == 1) {
        if (m_hypotheses->m_count) {
            SHypothesis *best = m_hypotheses->m_best[0];
            if (best) {
                switch (best->m_state) {
                case HYPOTHESIS_ROAD:
                    setPosition(best->m_heading, &best->m_position, 1);
                    break;
                case HYPOTHESIS_OFF_ROAD:
                    setPosition(best->m_heading, &best->m_position, 0);
                    break;
                }
            }
        }
    } else if (m_hypotheses->m_groups > 1) {
        SKdvPoint center = noPoint;
        int count = 0;
        SHypothesis *hypothesis;
        for (hypothesis = m_hypotheses->m_first; hypothesis; hypothesis = hypothesis->m_next) {
            if (isSettled(hypothesis)) {
                count++;
                center.m_x += hypothesis->m_position.m_x;
                center.m_y += hypothesis->m_position.m_y;
            }
        }
        if (count) {
            center.m_x /= count;
            center.m_y /= count;
            int radius = 0;
            for (hypothesis = m_hypotheses->m_first; hypothesis; hypothesis = hypothesis->m_next) {
                if (isSettled(hypothesis)) {
                    int distance = airDistance(&hypothesis->m_position, &center);
                    if (distance > radius)
                        radius = distance;
                }
            }
            if (airDistance(&center, currentPosition()) > radius)
                sopTask()->m_sensors.setPosition(&center, 0, NO_HEADING);
        }
    }
}
