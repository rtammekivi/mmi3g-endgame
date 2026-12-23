#ifndef SCOUTVIA_H
#define SCOUTVIA_H

#include "scoutLabel.h"

typedef struct ScoutPoint {
    int m_x;
    int m_y;
    short m_region;
    unsigned short m_number;
} ScoutPoint;

typedef struct ScoutVia {
    unsigned m_place;
    ScoutPoint m_point;
    int m_next;
    int m_previous;
    short m_index;
} ScoutVia;

typedef struct ScoutViaSettings {
    char m_reserved0[10];
    short m_ignoresVias;
    char m_reserved12[148];
    const void *m_places;
} ScoutViaSettings;

extern ScoutViaSettings *s_settings __asm__("d_09c452c4");
extern ScoutVia s_vias[] __asm__("d_09c45814");
extern const char s_argumentError[] __asm__("s_0942794c");

#endif
