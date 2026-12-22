/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "scoutTraffic.h"

typedef struct ScoutLevel {
    int m_link;
    short m_index;
    short m_reserved6;
    short m_reserved8;
    short m_reserved10;
    short m_reserved12;
    int m_first;
    int m_from;
    int m_to;
    int m_reserved28;
    int m_reserved32;
    int m_reserved36;
    int m_reserved40;
    int m_reserved44;
    char m_isDone;
    int m_reserved52[3];
    int m_last;
    int m_reserved68[13];
    short m_kind;
    int m_reserved124;
    int m_reserved128;
    short m_direction;
    short m_reserved134;
    short m_region;
    short m_reserved138;
    short m_reserved140;
    short m_reserved142;
    short m_reserved144;
    int m_reserved148;
    int m_reserved152;
    int m_reserved156;
    short m_reserved160;
    int m_reserved164;
} ScoutLevel;

enum { SCOUT_ERROR_LEVELS = 11, SCOUT_ERROR_LEVEL = 64, SCOUT_LEVELS = 40 };

extern short s_level __asm__("d_09c4571c");
extern ScoutLevel *s_levels __asm__("d_09c45720");
extern ScoutLevel *s_currentLevel __asm__("d_09c45724");
extern const char s_exFile[] __asm__("s_094277b8");
extern const char s_exError[] __asm__("s_09427810");

void scoutEnterLevel(int step) __asm__("FUN_082423f8");
void scoutCheckLevel(void) __asm__("FUN_08242524");

void scoutEnterLevel(int step)
{
    switch (step) {
    case 0:
        s_currentLevel = s_levels;
        s_level = 0;
        break;
    case 1:
        s_currentLevel++;
        s_level++;
        break;
    default:
        assertionFailed(0, s_exFile, 112);
        break;
    }
    if (s_level >= SCOUT_LEVELS)
        longjmp(s_errorContext, SCOUT_ERROR_LEVELS);
    s_currentLevel->m_link = -1;
    s_currentLevel->m_index = -1;
    s_currentLevel->m_reserved6 = 0;
    s_currentLevel->m_reserved8 = 0;
    s_currentLevel->m_reserved10 = 0;
    s_currentLevel->m_reserved12 = 0;
    s_currentLevel->m_first = 0;
    s_currentLevel->m_from = -1;
    s_currentLevel->m_to = -1;
    s_currentLevel->m_reserved36 = 0;
    s_currentLevel->m_reserved40 = 0;
    s_currentLevel->m_reserved44 = 0;
    s_currentLevel->m_isDone = 0;
    s_currentLevel->m_last = 0;
    s_currentLevel->m_kind = -1;
    s_currentLevel->m_reserved124 = 0;
    s_currentLevel->m_direction = 2;
    s_currentLevel->m_region = -1;
    s_currentLevel->m_reserved138 = 0;
    s_currentLevel->m_reserved140 = 0;
    s_currentLevel->m_reserved142 = 0;
    s_currentLevel->m_reserved144 = 0;
    s_currentLevel->m_reserved148 = 0;
    s_currentLevel->m_reserved152 = 0;
    s_currentLevel->m_reserved156 = 0;
    s_currentLevel->m_reserved160 = 0;
    s_currentLevel->m_reserved28 = 0;
    s_currentLevel->m_reserved32 = 0;
    s_currentLevel->m_reserved164 = 0;
}

void scoutCheckLevel(void)
{
    if (!s_currentLevel->m_first || !s_currentLevel->m_last || s_currentLevel->m_kind == -1)
        longjmp(s_errorContext, SCOUT_ERROR_LEVEL);
    if (s_currentLevel->m_link == -1 || s_currentLevel->m_index == -1 || s_currentLevel->m_from == -1
        || s_currentLevel->m_to == -1) {
        if (s_currentLevel->m_link == -1)
            s_currentLevel->m_link = 0;
        if (s_currentLevel->m_index == -1)
            s_currentLevel->m_index = 0;
        if (s_currentLevel->m_from == -1)
            s_currentLevel->m_from = 0;
        if (s_currentLevel->m_to == -1)
            s_currentLevel->m_to = 0;
        tmcTrace(&scoutTraceError, s_exError, SCOUT_ERROR_LEVEL, 175, errorText(SCOUT_ERROR_LEVEL));
    }
}
