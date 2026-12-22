/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "maneuverRecord.h"

class CSpeechJob;
struct SProfile;

struct SSpeechState {
    int m_0[8];
    int m_announcement;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

extern SSpeechState speechState __asm__("d_09cb8d9c");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern char isSignpostPreferred __asm__("d_098749a4");

int isNamed(const CRGSegInfo *street) __asm__("FUN_082968a8");
int isNumbered(const CRGSegInfo *street) __asm__("FUN_08296720");
SProfile *currentProfile() __asm__("FUN_0829b208");
int isStreetSpoken(const SProfile *profile) __asm__("FUN_0829b380");
int isNewStreet(SManeuverRecord *maneuver) __asm__("FUN_0828bd5c");
const int *wayState(const int *way) __asm__("FUN_0828b2d8");
short buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
short announceManeuver(CSpeechJob *job, SAnnouncement *data, int part, int isNow, SManeuverRecord *maneuver,
                       SManeuverRecord *other, int *announcement) __asm__("FUN_082a5ab8");

short announceManeuver(CSpeechJob *job, SAnnouncement *data, int part, int isNow, SManeuverRecord *maneuver, SManeuverRecord *other,
                       int *announcement)
{
    *announcement = 0;
    data->m_signpost = 0;
    if (part)
        data->m_signpost = signpostText(maneuver, other);
    data->m_symbols = maneuver->m_symbols;
    data->m_hasSymbols = maneuver->m_hasSymbols != 0;
    int isShort = 0;
    int isPlain = 0;
    switch (maneuver->m_kind) {
    case 9:
    case 10:
        isPlain = 1;
        isShort = isPlain;
        break;
    case 6:
        isShort = 1;
        break;
    case 7:
        if (maneuver->m_turn == 21 || maneuver->m_turn == 22)
            isPlain = 1;
        break;
    }
    switch (maneuver->m_isSpoken) {
    case 1:
    case 2:
    case 3:
        isPlain = 1;
        isShort = isPlain;
        break;
    }
    switch (maneuver->m_repeatedTurn) {
    case 1:
    case 2:
    case 3:
        isPlain = 1;
        isShort = isPlain;
        break;
    }
    if (other && other->m_route == 4 && other->m_isStraight > 0 && other->m_kind != 1) {
        isPlain = 1;
        isShort = isPlain;
    }
    switch (maneuver->m_announcement) {
    case 1:
        *announcement = 33;
        if (isNow)
            speechState.m_announcement = 3;
        break;
    case 8:
        if (!maneuver->m_isSpoken)
            *announcement = 37;
        break;
    case 9:
        if (!maneuver->m_isSpoken)
            *announcement = 38;
        break;
    case 19:
        if (!maneuver->m_isSpoken)
            *announcement = 39;
        break;
    case 12:
        *announcement = 41;
        if (isNow)
            speechState.m_announcement = 6;
        break;
    case 13:
        *announcement = 42;
        if (isNow)
            speechState.m_announcement = 5;
        break;
    case 14:
        *announcement = 44;
        if (isNow)
            speechState.m_announcement = 4;
        break;
    case 18:
        if (isNow)
            speechState.m_announcement = 14;
        break;
    case 20: {
        if (!part)
            break;
        CRGSegInfo *street = &maneuver->m_next;
        if (!isNamed(street))
            break;
        if (street->id() != 2 && !isNumbered(street))
            break;
        if (isStreetSpoken(currentProfile())) {
            if (isNewStreet(maneuver)) {
                if (!isShort && !*wayState(maneuver->m_way))
                    *announcement = 24;
            } else if (!isPlain && (vehicleSettings->m_mode == 2 || !*wayState(maneuver->m_way))) {
                if (maneuver->m_isSignposted) {
                    if (isSignpostPreferred)
                        *announcement = isPlain;
                    else
                        *announcement = 22;
                } else {
                    *announcement = 25;
                }
            }
        } else if (!isPlain && !isNewStreet(maneuver)) {
            *announcement = 26;
        }
        break;
    }
    }
    return buildSentence(job, part, *announcement, data);
}
