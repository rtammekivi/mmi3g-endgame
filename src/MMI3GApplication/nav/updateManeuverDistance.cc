/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */

struct SLaneChange {
    int m_distance;
    char m_reserved4[6 - 4];
    short m_before;
    short m_after;
    short m_lane;
    int m_value;
};

struct SManeuver {
    char m_reserved0[0x288];
    int m_distance;
    int m_value;
    short m_lane;
    char m_isNear;
    char m_reserved293[0x2a0 - 0x293];
    SLaneChange m_changes[50];
    short m_count;
    char m_reserved5c2[0xcf8 - 0x5c2];
    int m_start;
    char m_reservedcfc[0xd44 - 0xcfc];
    int m_end;
};

struct SGuidanceSwitches {
    char m_reserved0[0xfc];
    int m_leadDistance;
};

extern SGuidanceSwitches guidanceSwitches __asm__("d_0987496c");

int isActive(const SManeuver *maneuver) __asm__("FUN_0821e930");
void updateDistance(SManeuver *maneuver, int distance, int remaining) __asm__("FUN_0828c2cc");

static inline int readCount(const short *count)
{
    return *count;
}

void updateDistance(SManeuver *maneuver, int distance, int remaining)
{
    if (!isActive(maneuver))
        return;
    maneuver->m_isNear = 0;
    maneuver->m_lane = -1;
    maneuver->m_distance = 0;
    if (distance < maneuver->m_end - guidanceSwitches.m_leadDistance)
        return;
    if (remaining <= maneuver->m_end) {
        maneuver->m_lane = 0;
        return;
    }

    short *count = &maneuver->m_count;
    int last = *count;
    maneuver->m_distance = maneuver->m_changes[last - 1].m_distance - maneuver->m_start;
    maneuver->m_lane = maneuver->m_changes[last - 1].m_lane;
    maneuver->m_value = maneuver->m_changes[last - 1].m_value;
    if (remaining > maneuver->m_changes[*count - 1].m_distance)
        return;
    for (short i = 0; i < readCount(&maneuver->m_count); i++) {
        if (remaining <= maneuver->m_changes[i].m_distance) {
            maneuver->m_lane = maneuver->m_changes[i].m_lane;
            maneuver->m_value = maneuver->m_changes[i].m_value;
            maneuver->m_distance = remaining - maneuver->m_start;
            if (maneuver->m_distance < 0)
                maneuver->m_distance = 0;
            if (remaining > maneuver->m_changes[i].m_distance - maneuver->m_changes[i].m_before)
                maneuver->m_isNear = 1;
            else if (i && remaining < maneuver->m_changes[i - 1].m_distance + maneuver->m_changes[i].m_after)
                maneuver->m_isNear = 1;
            return;
        }
    }
}
