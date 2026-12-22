/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutLabel.h"

typedef struct ScoutVia {
    unsigned m_place;
    int m_reserved4[3];
    unsigned m_next;
    unsigned m_previous;
    int m_reserved24;
} ScoutVia;

typedef struct ScoutViaSettings {
    char m_reserved0[160];
    const void *m_places;
} ScoutViaSettings;

extern ScoutViaSettings *s_settings __asm__("d_09c452c4");
extern ScoutVia s_vias[] __asm__("d_09c45814");
extern const char s_argumentError[] __asm__("s_0942794c");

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
