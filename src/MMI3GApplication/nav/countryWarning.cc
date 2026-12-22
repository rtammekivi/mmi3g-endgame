/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SWarningLevel {
    unsigned char m_level;
    char m_1[15];
};

struct SWarningSettings {
    int m_isValid;
    int m_4[2];
    int m_isKnown;
    int m_hasTunnel;
    int m_20[16];
    int m_hasToll;
    int m_88[2];
    int m_hasVignette;
    int m_100[11];
    SWarningLevel m_levels[12];
    char m_336[64];
    char m_urban;
    char m_401[15];
    char m_motorway;
};

extern SWarningSettings warningSettings __asm__("d_09cb7e6c");
extern const char s_unhandled[] __asm__("s_094639ac");

int warningLevel(int option) __asm__("FUN_082b31e0");

int warningLevel(int option)
{
    if (!warningSettings.m_isValid)
        return 0;
    switch (option) {
    case 0:
        return 0;
    case 1:
        return warningSettings.m_levels[0].m_level;
    case 2:
        return warningSettings.m_levels[1].m_level;
    case 3:
        return warningSettings.m_levels[2].m_level;
    case 4:
        return warningSettings.m_levels[3].m_level;
    case 5:
        return warningSettings.m_levels[4].m_level;
    case 6:
        return warningSettings.m_levels[5].m_level;
    case 8:
        return warningSettings.m_levels[6].m_level;
    case 9:
        return warningSettings.m_levels[7].m_level;
    case 10:
        return warningSettings.m_levels[8].m_level;
    case 11:
        return warningSettings.m_levels[9].m_level;
    case 12:
        return warningSettings.m_levels[10].m_level;
    case 13:
        return warningSettings.m_levels[11].m_level;
    case 17:
        if (warningSettings.m_urban != 3)
            return 32;
        return 3;
    case 18:
        if (warningSettings.m_motorway != 3)
            return 64;
        return 3;
    }
    if (!warningSettings.m_isKnown)
        return 2;
    switch (option) {
    case 7:
        if (warningSettings.m_hasTunnel)
            return warningSettings.m_levels[5].m_level;
        break;
    case 14:
        if (warningSettings.m_hasToll)
            return 16;
        return 3;
    case 15:
        if (warningSettings.m_hasVignette)
            return 16;
        return 3;
    default:
        rgTrace(&traceSpeech, s_unhandled, option);
        break;
    }
    return 3;
}
