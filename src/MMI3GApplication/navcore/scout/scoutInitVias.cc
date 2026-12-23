/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-exceptions -fno-rtti -fno-omit-frame-pointer */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "scoutVia.h"

typedef struct ScoutPlaceInfo {
    ScoutPoint m_point;
    int m_endX;
    int m_endY;
    int m_reserved20[11];
} ScoutPlaceInfo;

extern int s_viaCount __asm__("d_09c45810");
extern char s_showsVias __asm__("d_09c43e7b");
extern char s_ways[] __asm__("d_09c4251c");
extern ScoutPoint s_startPoint __asm__("d_09c43ee8");
extern ScoutPoint s_targetPoint __asm__("d_09c43e90");
extern int s_airDistanceScale __asm__("d_09a32ba4");
extern TmcTraceChannel scoutTraceMarks __asm__("d_09bf0114");
extern TmcTraceChannel scoutTraceInfo __asm__("d_09c41614");
extern const char s_initVia[] __asm__("s_09427938");
extern const char s_ignoreVias[] __asm__("s_09427940");
extern const char s_via[] __asm__("s_094279b0");

enum { SCOUT_ERROR_PLACE = 60 };

int countActiveVias(const void *ways) __asm__("FUN_0823d04c");
int findVia(const void *ways, short *index, unsigned *place, short via) __asm__("FUN_0823cfb4");
int readPlace(const void *places, short index, ScoutPlaceInfo *info) __asm__("FUN_08ed08dc");
int distanceBetween(const ScoutPoint *from, const ScoutPoint *to) __asm__("FUN_0827c6ac");
void scoutInitVias(void) __asm__("FUN_082469f8");

void scoutInitVias(void)
{
    ScoutVia routes[12];
    int lengths[12];
    short index;
    ScoutPlaceInfo info;
    ScoutPoint end;
    unsigned place;
    int i;

    tmcTrace(&scoutTraceMarks, s_initVia);
    if (s_showsVias == 1 && s_settings->m_ignoresVias)
        tmcTrace(&scoutTraceInfo, s_ignoreVias);

    s_viaCount = countActiveVias(s_ways);
    for (i = 0; i < s_viaCount; i++) {
        ScoutPoint *point;

        if (!findVia(s_ways, &index, &place, i)) {
            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_PLACE, 102, errorText(SCOUT_ERROR_PLACE));
            continue;
        }
        s_vias[i + 2].m_index = index;
        s_vias[i + 2].m_place = place;
        if (readPlace(s_settings->m_places, index, &info) < 0) {
            tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_PLACE, 112, errorText(SCOUT_ERROR_PLACE));
            continue;
        }
        point = &s_vias[i + 2].m_point;
        *point = info.m_point;
        end = info.m_point;
        if (s_showsVias == 1)
            tmcTrace(&scoutTraceInfo, s_via, info.m_point.m_x, info.m_point.m_y, info.m_point.m_number);
        end.m_x = info.m_endX;
        end.m_y = info.m_endY;
        lengths[i + 2] = distanceBetween(point, &end) * 8 / 10;
    }

    s_vias[0].m_point = s_vias[1].m_point = s_startPoint;
    s_vias[0].m_place = s_vias[1].m_place = 0;
    lengths[s_viaCount + 2] = lengths[s_viaCount + 3] = 0;
    lengths[1] = lengths[0] = 0;
    s_vias[s_viaCount + 2].m_point = s_vias[s_viaCount + 3].m_point = s_targetPoint;
    s_vias[s_viaCount + 2].m_place = s_vias[s_viaCount + 3].m_place = 0;

    routes[0].m_previous = routes[0].m_next = 0;
    for (i = 1; i < s_viaCount + 3; i++) {
        routes[i].m_next = distanceBetween(&s_vias[i].m_point, &s_vias[i - 1].m_point);
        routes[i].m_previous = distanceBetween(&s_vias[i].m_point, &s_vias[i + 1].m_point);
    }
    routes[s_viaCount + 3].m_next = 0;
    routes[s_viaCount + 3].m_previous = 0;

    for (i = 1; i < s_viaCount + 3; i++) {
        int nextLength = lengths[i];
        int next = routes[i].m_next - nextLength;
        int previous = routes[i].m_previous - nextLength;
        int previousLength = lengths[i];

        if (next < 0) {
            next = 0;
            nextLength = 0;
        }
        if (previous < 0) {
            previous = 0;
            previousLength = 0;
        }
        s_vias[i].m_next = (routes[i + 1].m_next * 100 - next * s_airDistanceScale) / 100 - nextLength;
        s_vias[i].m_previous = (routes[i - 1].m_previous * 100 - previous * s_airDistanceScale) / 100 - previousLength;
    }
}
