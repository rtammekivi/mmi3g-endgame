#ifndef NAVMANEUVERS_H
#define NAVMANEUVERS_H

struct SManeuverPoint {
    int m_x;
    int m_y;
    unsigned char m_8;
    unsigned char m_9;
    short m_heading;
};

struct SManeuver {
    char m_0[548];
    char m_spot[24];
    char m_23c[64];
    unsigned int m_state;
    int m_length;
    char m_284[28];
    int m_shownDistance;
    short m_shownStep;
    short m_shownRest;
    char m_2a8[2];
    short m_shownFlags;
    char m_2ac[12];
    short m_isRepeated;
    char m_2ba[774];
    short m_isAnnounced;
    char m_5c2[22];
    char m_isAhead;
    char m_5d9[7];
    int m_action;
    char m_5e4[4];
    int m_turnKind;
    char m_5ec[20];
    int m_vectors[70];
    int m_nextVectors[70];
    char m_830[1152];
    int m_start;
    int m_passed;
    int m_passedLength;
    int m_index;
    char m_cc0[4];
    SManeuverPoint m_point;
    char m_cd0[12];
    int m_flags;
    char m_ce0[20];
    short m_heading;
    char m_cf6[2];
    int m_distance;
    char m_cfc[4];
    int m_endIndex;
    char m_d04[52];
    short m_endHeading;
    char m_d3a[14];
};

extern SManeuver *s_maneuvers[8] __asm__("d_09cc74e0");
extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_errorTrace[] __asm__("d_09cb7b74");
extern int s_maneuverTrace[] __asm__("d_09cb7b34");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int isManeuverActive(SManeuver *maneuver) __asm__("FUN_0821e930");
int isLastManeuver(SManeuver *maneuver) __asm__("FUN_0828b5bc");
void resetManeuver(SManeuver *maneuver) __asm__("FUN_0828b8ec");

#endif
