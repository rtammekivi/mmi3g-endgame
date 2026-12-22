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
    int m_shownKind;
    int m_followDistance;
    int m_28c;
    short m_followCount;
    short m_292;
    short m_id;
    signed char m_isLinked;
    signed char m_isClose;
    signed char m_isSameTurn;
    char m_299[7];
    int m_shownDistance;
    short m_shownStep;
    short m_shownRest;
    char m_2a8[2];
    short m_shownFlags;
    char m_2ac[12];
    short m_isRepeated;
    char m_2ba[774];
    short m_isAnnounced;
    char m_5c2[18];
    int m_approachLength;
    char m_isAhead;
    char m_5d9[2];
    char m_isFarAhead;
    char m_isLongAhead;
    char m_5dd[3];
    int m_action;
    int m_removeKind;
    int m_turnKind;
    int m_5ec;
    int m_combination;
    int m_5f4[2];
    int m_laneKind;
    int m_vectors[70];
    int m_nextVectors[70];
    char m_830[1152];
    int m_start;
    int m_passed;
    int m_passedLength;
    int m_index;
    char m_cc0[4];
    SManeuverPoint m_point;
    int m_startFlags;
    int m_startKind;
    int m_cd8;
    int m_flags;
    char m_ce0[20];
    short m_heading;
    char m_cf6[2];
    int m_distance;
    int m_startLength;
    int m_endIndex;
    char m_d04[16];
    int m_endFlags;
    int m_endKind;
    char m_d1c[28];
    short m_endHeading;
    char m_d3a[10];
    int m_endLength;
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
