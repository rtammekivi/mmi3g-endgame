/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGIZManeuverArray.h"
#include "CGManeuverTile.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_0983a028");
extern const char s_state[] __asm__("s_0983a094");
extern const CHBTraceInfo traceSelect __asm__("d_09d0f340");

void CGIZManeuverArray::select(const CGManeuverTile *tiles, unsigned amount, unsigned maxDistance, unsigned char mode,
                               int withRoundabouts, int ignoreInfo)
{
    CHBTrace trace(&traceSelect);
    int isLoaded[Capacity];
    short i;
    for (i = m_count - 1; i >= 0; i--) {
        isLoaded[i] = 0;
        m_maneuvers[i].m_state = CGManeuver::Hidden;
        if (tiles) {
            for (unsigned short j = 0; j < amount; j++) {
                if (tiles[j].isLoaded() && tiles[j].hasManeuver(m_maneuvers[i].m_id)) {
                    isLoaded[i] = 1;
                    break;
                }
            }
        }
    }
    if (mode == SelectAll) {
        for (i = m_count - 1; i >= 0; i--) {
            if (!isLoaded[i])
                m_maneuvers[i].m_state = CGManeuver::Single;
        }
    } else {
        if (mode != SelectCombined)
            hbAssertFailed(162, s_file);
        for (i = 0; i < m_count; i++) {
            trace.info(s_state, i, ((m_maneuvers[i].m_flags >> 3 & 1) || (m_maneuvers[i].m_flags >> 4 & 1)), isLoaded[i]);
            if (isLoaded[i])
                continue;
            const int kind = m_maneuvers[i].kind();
            bool isTurn = kind == CGManeuver::TurnLeft || kind == CGManeuver::TurnRight;
            bool isDestination = kind == CGManeuver::Destination;
            if (i < m_count - 1) {
                isTurn = isTurn || (m_maneuvers[i + 1].m_flags & 7) == CGManeuver::TurnLeft
                    || (m_maneuvers[i + 1].m_flags & 7) == CGManeuver::TurnRight;
                isDestination = isDestination || m_maneuvers[i + 1].kind() == CGManeuver::Destination;
            }
            if (i < m_count - 1 && (m_maneuvers[i].kind() != CGManeuver::Roundabout || withRoundabouts) && (!isTurn || m_25c)
                && !isDestination) {
                int isPair = 0;
                if (!ignoreInfo && m_maneuvers[i].isCombined()) {
                    isPair = 1;
                } else if (m_maneuvers[i].m_distanceToNext < maxDistance) {
                    const int hasNext = m_maneuvers[i + 1].m_distanceToNext != -1 || i == 0;
                    if (hasNext)
                        isPair = 1;
                    else if (m_maneuvers[i + 1].m_distanceToNext == -1 && i == m_count - 2)
                        break;
                }
                if (isPair) {
                    m_maneuvers[i].m_state = CGManeuver::Combined;
                    i++;
                    m_maneuvers[i].m_state = CGManeuver::Hidden;
                    continue;
                }
            }
            if ((m_maneuvers[i].m_distanceToNext == -1 || !ignoreInfo && m_maneuvers[i].isCombined()) && isLast(i)
                && (!isTurn || m_25c) && !isDestination)
                m_maneuvers[i].m_state = CGManeuver::Hidden;
            else
                m_maneuvers[i].m_state = CGManeuver::Single;
        }
    }
}
