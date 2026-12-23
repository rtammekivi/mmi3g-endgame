/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _ZN10CRGSegInfoC1ERK5CTwid=0x082964e4 _ZN12CStreetAheadC1Ev=0x08296ac4 _ZN10CSpeechJobC1Ev=0x082d2d9c */
#pragma interface
#include "ISpeechOutput.h"
#include "CRGRouteList.h"
#include "maneuverRecord.h"
#include "rgTrace.h"

class CStreetAhead {
public:
    CStreetAhead();

    CTwid find(CRGRouteList *list, int index) __asm__("FUN_08296e68");

    int m_0;
};

class CSpeechJob {
public:
    CSpeechJob();

    int finish() __asm__("FUN_082d3110");

    int m_0[132];
};

struct SSpeechState {
    int m_0[7];
    int m_active;
    int m_32[6];
    short m_street;
};

extern CRGSegInfo currentSegment __asm__("d_09cafd44");
extern SSpeechState speechState __asm__("d_09cb8d9c");
extern int currentElement __asm__("d_09cafe60");
extern char isStreetKindSpoken __asm__("d_098749b2");
extern char isAnnouncementOpen __asm__("d_09cb88b0");
extern signed char speechPending __asm__("d_09cb3f5c");

extern const char s_call[] __asm__("s_09461278");
extern const char s_notSpeakable[] __asm__("s_09461290");
extern const char s_differentNext[] __asm__("s_094612c0");
extern const char s_differentScan[] __asm__("s_0946130c");
extern const char s_unknown[] __asm__("s_09461360");
extern const char s_name[] __asm__("s_094613a4");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int hasStreetKind(CRGRouteList *list, int index) __asm__("FUN_082985bc");
const CTwid *segment(const CRGSegInfo *street) __asm__("FUN_0821e91c");
int isMessageNumber(short number) __asm__("FUN_082abfe4");
int streetPhase(SManeuverRecord *maneuver, int kind) __asm__("FUN_0828bed4");
int splitPhase(int phase, int *first, int *second) __asm__("FUN_082afb00");
void stopAnnouncement() __asm__("FUN_082a4740");
void resetSpeech() __asm__("FUN_082a7b84");
void markSpoken(SManeuverRecord *maneuver) __asm__("FUN_082a4a48");
short buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int timeToNextAnnouncement() __asm__("FUN_082b5a98");
int currentTime() __asm__("FUN_082ad058");
void startOutput(int source) __asm__("FUN_082a603c");
void traceAnnouncement(const char *caller, int flags, int result) __asm__("FUN_082a5270");
struct SStreetRecord {
    int m_id;
    unsigned short m_number;
    char m_6;
    char m_name[224];
    char m_231[13];
};

struct SSpokenAnnouncement {
    int m_distance;
    SStreetRecord m_record;
    int m_side;
    int m_street;
    short m_exitNumber;
    short m_road;
    char m_direction;
    char m_isRamp;
    int m_phase[2];
    const char *m_signpost;
    const char *m_symbols;
    int m_hasSymbols;
    int m_284[6];
    int m_numbering;
    short m_lane;
};

short zfsage_folgen(int flags, int isFirst, int isLater, SManeuverRecord *maneuver) __asm__("FUN_082a7e10");

static inline int areBoth(int first, int second)
{
    return first & second;
}

short zfsage_folgen(int flags, int isFirst, int isLater, SManeuverRecord *maneuver)
{
    int isSpoken = flags & 1;
    int isShown = flags & 2;
    int wasSpoken = 0;
    int wasShown = 0;
    SSpokenAnnouncement data;
    memset(&data, 0, sizeof(data));
    if (isSpoken) {
        rgTrace(&traceDebug, s_call, isSpoken, isShown, isFirst);
        fillAnnouncement((SAnnouncement *)&data, maneuver);
        if (data.m_record.m_231[5] && !isMessageNumber(data.m_record.m_number)) {
            rgTrace(&traceInfo, s_notSpeakable, data.m_record.m_name);
            memset(&data.m_record, 0, sizeof(data.m_record));
            if (maneuver->m_announcement == 20)
                maneuver->m_announcement = 0;
        }
        SSpokenAnnouncement *out = &data;
        splitPhase(streetPhase(maneuver, 1), &out->m_phase[0], &out->m_phase[1]);
        memcpy(&out->m_record, &currentSegment, sizeof(out->m_record));
        CRGSegInfo street(*segment(&maneuver->m_previous));
        if (street.isUsable()) {
            if (out->m_record.m_id != street.id()) {
                int isKnown = 0;
                if (isStreetKindSpoken && hasStreetKind(routeList(), currentElement)) {
                    CStreetAhead ahead;
                    CTwid twid = ahead.find(routeList(), currentElement);
                    if (twid.m_id & 0x7ffe) {
                        CRGSegInfo next(twid);
                        int nextRecord[61];
                        next.copyRecord((SSegmentRecord *)nextRecord, 0);
                        if (next.isUsable()
                            && !routeList()->isStreetChange(nextRecord, twid.m_direction, segment(&street)->m_direction)) {
                            out->m_record.m_id = nextRecord[0];
                            isKnown = 1;
                        }
                    }
                }
                if (!isKnown) {
                    rgTrace(&traceDebug, s_differentNext);
                    out->m_record.m_id = 0;
                }
            } else if (routeList()->isStreetChange((int *)&out->m_record, currentElement, segment(&street)->m_direction)) {
                rgTrace(&traceDebug, s_differentScan);
                out->m_record.m_id = 0;
            }
        } else {
            rgTrace(&traceDebug, s_unknown);
            out->m_record.m_id = 0;
        }
    }
    stopAnnouncement();
    bool isNumbered = (data.m_phase[0] == 6) | (data.m_phase[0] == 2);
    if (isShown) {
        resetSpeech();
        markSpoken(maneuver);
        speechState.m_street = 0;
        speechState.m_active = 1;
        if (data.m_phase[0] == 6) {
            speechState.m_active = 46;
            speechState.m_street = data.m_phase[1];
        } else if (data.m_phase[0] == 2) {
            speechState.m_active = 42;
            speechState.m_street = data.m_phase[1];
        }
        wasShown = 1;
    }
    if (isSpoken) {
        CSpeechJob job;
        int phrase = 0;
        speechOutput->stop();
        speechOutput->setNumbering(data.m_numbering);
        if (maneuver->m_turn == 23 && maneuver->m_640[1] > 0 && maneuver->m_640[1] <= 2) {
            phrase = 21;
        } else if ((isFirst && isNumbered && data.m_phase[1] <= 9) || isLater) {
            do {
                if (isNumbered) {
                    phrase = 14;
                    if (!areBoth(data.m_phase[1] > 0, !isLater))
                        break;
                    if (data.m_phase[1] > 9) {
                        phrase = 13;
                        break;
                    }
                }
                phrase = 14;
            } while (0);
        } else if (isFirst && !isLater) {
            phrase = 14;
        }
        if (data.m_phase[1] <= 0)
            phrase = 10;
        if (isNumbered && !isMessageNumber(data.m_phase[1])) {
            phrase = 13;
            data.m_phase[1] = 0;
        }
        if (phrase)
            buildSentence(&job, isSpoken, phrase, (SAnnouncement *)&data);
        speechOutput->speakLane(data.m_phase[1]);
        speechOutput->speakStreet(data.m_street, 0);
        speechOutput->setPhrase(data.m_distance);
        speechOutput->speakTurn(data.m_phase[0]);
        speechOutput->speakSignpost(data.m_signpost);
        speechOutput->speakExit(data.m_record.m_id, 0);
        int time = timeToNextAnnouncement();
        if (time > 0)
            speechOutput->finishAt(currentTime() + time / 10);
        startOutput(1749);
        wasSpoken = (short)job.finish();
        if (isNumbered && data.m_phase[1] > 0)
            speechPending = 1;
    }
    isAnnouncementOpen = 0;
    int spoken = wasSpoken != 0;
    short result;
    if (wasShown)
        result = spoken | 2;
    else
        result = spoken;
    traceAnnouncement(s_name, flags, result);
    return result;
}
