/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "maneuverRecord.h"
#include "rgTrace.h"

struct SCountrySettings {
    int m_0[9];
    int m_signpostMode;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

extern SCountrySettings countrySettings __asm__("d_09a5b274");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern const short *characterTypes __asm__("d_09a610f0");
extern char spokenSignpost[] __asm__("d_09cb7858");
extern const char s_empty[] __asm__("s_09461074");
extern const char s_taken[] __asm__("s_09461048");

char *copyText(char *target, const char *text) __asm__("FUN_08048cd0");
char *copyText(char *target, const char *text, unsigned int size) __asm__("FUN_0804b1ac");
unsigned int textLength(const char *text) __asm__("FUN_0804cc08");
char *appendText(char *target, const char *text) __asm__("FUN_0804a8ec");

static inline int hasFlag(int flags, int flag)
{
    return flags & flag;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline void appendName(char *target, const char *text, unsigned int size)
{
    if (size >= textLength(text) + 3)
        appendText(target, text);
}

const char *signpostText(const SManeuverRecord *maneuver, const SManeuverRecord *other)
{
    const char *text = 0;
    if (countrySettings.m_signpostMode == 1)
        return 0;
    if (countrySettings.m_signpostMode == 2 && vehicleSettings->m_mode != 1)
        return 0;
    if (other) {
        if (!isLast(maneuver) && maneuver->m_turn > 1 && maneuver->m_turn <= 19) {
            maneuver = other;
        } else {
            int distance = maneuver->m_exitDistance - other->m_start;
            if (maneuver->m_isSignposted && (maneuver->m_from.m_attributes & 0x1c00) != 0x1400
                && (maneuver->m_to.m_attributes & 0x1c00) != 0x1400 && maneuver->m_announcement == 20
                && hasFlag(maneuver->m_to.m_restrictions, 128) && !maneuver->m_hasSignpost && other->m_announcement == 20
                && hasFlag(other->m_from.m_restrictions, 128) && areBoth(other->m_hasSignpost > 0, distance > 0) && distance <= 999) {
                rgTrace(&traceInfo, s_taken);
                maneuver = other;
            }
        }
    }
    if (maneuver->m_hasSignpost) {
        char name[225];
        copyText(spokenSignpost, s_empty);
        copyText(name, maneuver->m_signpost, sizeof(name));
        char *p;
        for (p = name; *p; p++) {
            if (*p == '(') {
                *p = 0;
                break;
            }
        }
        if (p > name) {
            for (char *last = p - 1; *last == ' '; last--) {
                *last = 0;
                if (last <= name)
                    break;
            }
        }
        for (p = name; characterTypes[*p] & 0x144; p++)
            ;
        if (*p)
            appendName(spokenSignpost, p, 680);
        for (p = spokenSignpost; *p; p++) {
            if (isEither(*p == '-', *p == '(') || *p == ')' || *p == '/')
                *p = ' ';
        }
        text = spokenSignpost;
    }
    return text;
}
