/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutVia.h"

int findPlace(unsigned *place, const void *places, unsigned link) __asm__("FUN_08ed0954");
int scoutNextVia(int via, unsigned link, int isReverse, unsigned *next) __asm__("FUN_08246d74");

int scoutNextVia(int via, unsigned link, int isReverse, unsigned *next)
{
    if (!next) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 202, errorText(SCOUT_ERROR_ARGUMENT));
        return via;
    }
    *next = 0;
    if (!link) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 204, errorText(SCOUT_ERROR_ARGUMENT));
        return via;
    }
    if (s_vias[via].m_place) {
        const unsigned unknown = ~s_vias[via].m_place;
        unsigned place = unknown;
        if (findPlace(&place, s_settings->m_places, link) >= 0 && unknown != place) {
            if (isReverse) {
                *next = s_vias[via].m_previous;
                via--;
            } else {
                *next = s_vias[via].m_next;
                via++;
            }
        }
    }
    return via;
}
