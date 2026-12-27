/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
struct SPassedWay {
    int m_distance;
    char m_4[6];
    short m_isLast;
    int m_12;
};

struct SPassedManeuver {
    char m_0[636];
    int m_action;
    char m_280[32];
    SPassedWay m_ways[50];
    short m_wayCount;
    char m_5c2[1846];
    int m_start;
};

int maneuverDistance(SPassedManeuver *maneuver) __asm__("FUN_0828f7dc");

int maneuverDistance(SPassedManeuver *maneuver)
{
    if (maneuver->m_action != 4)
        return -1;
    int distance = -1;
    for (short i = 0; i < maneuver->m_wayCount; i++) {
        distance = maneuver->m_ways[i].m_distance - maneuver->m_start;
        if (maneuver->m_ways[i].m_isLast > 0)
            break;
    }
    return distance;
}
