/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#pragma interface
#include "ISpeechOutput.h"
#include "maneuverRecord.h"
#include "rgTrace.h"

class CSpeechJob {
public:
    CSpeechJob() { clear(); }

    void clear() __asm__("FUN_082d2d9c");
    int isStarted() __asm__("FUN_082d2fb8");
    int repeat(int part) __asm__("FUN_082d2ed0");
    int start() __asm__("FUN_082d3110");

    int m_0[3];
    char m_isUsed;
    char m_13[515];
};

class CSpeechDriver {
public:
    virtual void v0() = 0;
    virtual void v4() = 0;
    virtual void prepare(SManeuverRecord *maneuver, SManeuverRecord *other) = 0;
};

struct SAnnouncementState {
    int m_0[7];
    int m_phase;
    int m_32;
    int m_options;
    int m_40[7];
    short m_isMainSpoken;
};

struct SGuidanceState {
    int m_0;
    int m_status;
};

struct SVehicleSettings {
    int m_0[2];
    int m_mode;
};

struct SGuidanceList;
struct SDisplayData;

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern int systemSettings[] __asm__("d_098749e8");
extern char isSpeechPending __asm__("d_09cb3f5c");
extern char wasTurnAround __asm__("d_09cb88b0");
extern int currentElement __asm__("d_09cafe60");

extern char isPairRequired __asm__("d_098749a6");
extern char isMotorwayPaired __asm__("d_098749a8");
extern char isSymbolShown __asm__("d_098749af");
extern int maneuverPlan __asm__("d_09cb8914");
extern char speechSymbols[] __asm__("d_09cb8918");
extern CRGSegInfo currentSegment __asm__("d_09cafd44");

extern const char s_start[] __asm__("s_0946167c");
extern const char s_number[] __asm__("s_09461694");
extern const char s_turnWithoutSide[] __asm__("s_094616c4");
extern const char s_driveWithoutSide[] __asm__("s_094616f4");
extern const char s_followWithoutSide[] __asm__("s_09461720");
extern const char s_turnAround[] __asm__("s_09461754");
extern const char s_unknown[] __asm__("s_09461798");
extern const char s_nothingToSay[] __asm__("s_094617c4");
extern const char s_laneInfo[] __asm__("s_0946151c");
extern const char s_name[] __asm__("s_094617f0");

struct SPriority;
struct SProfile;
struct SSpeechDriver;

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
CSpeechDriver *speechDriver() __asm__("FUN_0829b6c8");
void muteSpeech() __asm__("FUN_082a4bc8");
int isMessageNumber(short number) __asm__("FUN_082abfe4");
int buildPlain(CSpeechJob *job, int isPlain, int part, int isMain, SManeuverRecord *maneuver, SManeuverRecord *other) __asm__("FUN_082a570c");
int buildAnnouncement(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a55b4");
int buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int readStreet(int first, int last, SStreetRecord *record) __asm__("FUN_082a4c4c");
void *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(void *options) __asm__("FUN_0829acf0");
const CTwid *segment(const CRGSegInfo *street) __asm__("FUN_0821e91c");
void countTurnAround(const SManeuverRecord *maneuver) __asm__("FUN_082a4be0");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int line) __asm__("FUN_082a603c");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
void calculateManeuverLanes(SGuidanceList *list, SManeuverRecord *maneuver, SManeuverRecord *next) __asm__("FUN_082c4a24");
const void *maneuverWay(const SManeuverRecord *maneuver) __asm__("FUN_082a4208");
int isOnElement(const void *way, int element) __asm__("FUN_082869a4");
int wayId(const void *way) __asm__("FUN_082866f2");
SDisplayData *displayData() __asm__("FUN_082a7b24");
void setLaneInfo(SDisplayData *display, const void *way) __asm__("FUN_082a43dc");
void readDoubleTurn(const SManeuverRecord *first, const SManeuverRecord *second, int *announcement) __asm__("FUN_082a4d78");
void traceResult(const char *caller, int flags, int result) __asm__("FUN_082a5270");
void resetSpeech() __asm__("FUN_082a7b84");
void planManeuvers(SAnnouncement *data, SManeuverRecord *maneuver, int isNew) __asm__("FUN_082a897c");
void setTarget(const SManeuverRecord *maneuver) __asm__("FUN_082a49b4");
void copySpeechDetails(int *plan, const SManeuverRecord *maneuver, const SManeuverRecord *other) __asm__("FUN_082a4a70");
void buildPair(CSpeechJob *job, SManeuverRecord *maneuver, SManeuverRecord *other) __asm__("FUN_082a5db0");
short announceManeuver(CSpeechJob *job, SAnnouncement *data, int part, int isNow, SManeuverRecord *maneuver,
                       SManeuverRecord *other, int *announcement) __asm__("FUN_082a5ab8");
SProfile *currentProfile() __asm__("FUN_0829b208");
int isTurnAroundSpoken(SProfile *profile) __asm__("FUN_0829b394");
int isExitSpoken(SProfile *profile) __asm__("FUN_0829b3aa");
int turnPhrase(const SManeuverRecord *maneuver, int second, int third) __asm__("FUN_082a52c0");
int isMotorway(int street) __asm__("FUN_08edbfe4");
SSpeechDriver *phraseDriver() __asm__("FUN_082d2d1c");
int isDriverBusy(SSpeechDriver *driver) __asm__("FUN_082a4440");
int buildDistance(CSpeechJob *job, int part, int phase, int unused) __asm__("FUN_082a6288");
SPriority *priorityOf(SManeuverRecord *maneuver) __asm__("FUN_0828c430");
void setPriority(SPriority *priority, int value) __asm__("FUN_0828b5d4");
int buildStreet(CSpeechJob *job, const CRGSegInfo *segment) __asm__("FUN_082a5d5c");
const char *roadPrefix(const SStreetRecord *road) __asm__("FUN_082abf08");
int roadLetter(const SStreetRecord *road, int part) __asm__("FUN_082ac860");
short roadNumber(const SStreetRecord *road) __asm__("FUN_082abfd0");
void speakSymbols(const char *symbols) __asm__("FUN_082a5530");
bool isWaypoint(const SManeuverRecord *maneuver) __asm__("FUN_0828b630");
void markSpoken(SManeuverRecord *maneuver) __asm__("FUN_082a4a48");
void startSpeech() __asm__("FUN_082a4740");
int announceEarly(unsigned int flags, int isForced, SManeuverRecord *maneuver, SManeuverRecord *other) __asm__("FUN_082aab1c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isOnMotorway(const SManeuverRecord *maneuver)
{
    return isMotorway(*(const int *)&maneuver->m_next) != 0;
}

int announceEarly(unsigned int flags, int isForced, SManeuverRecord *maneuver, SManeuverRecord *other)
{
    SAnnouncement data;
    int announcement = 0;
    int following = 0;
    int spoken = 0;
    int phrase;
    speechDriver()->prepare(maneuver, other);
    int isNow = flags & 1;
    int isMain = flags & 2;
    int isUnspoken = 0;
    if (isNow) {
        rgTrace(&traceDebug, s_start, isNow, isMain, isForced);
        fillAnnouncement(&data, maneuver);
        if (data.m_record.m_isNumbered && !isMessageNumber(data.m_record.m_number)) {
            rgTrace(&traceInfo, s_number, data.m_record.m_name);
            memset(&data.m_record, 0, sizeof(data.m_record));
            if (maneuver->m_announcement == 20)
                maneuver->m_announcement = 0;
        }
    }
    if (isMain) {
        resetSpeech();
        planManeuvers(&data, maneuver, 0);
        setTarget(maneuver);
    }
    copySpeechDetails(&maneuverPlan, maneuver, other);
    CSpeechJob job;
    speechOutput->stop();
    speechOutput->setNumbering(data.m_numbering);
    if (isNow) {
        if (!isLast(maneuver) && maneuver->m_turn > 1 && maneuver->m_turn <= 19) {
            if (isPairRequired)
                buildPair(&job, maneuver, other);
            else
                buildPlain(&job, isForced, isNow, 0, maneuver, other);
            job.repeat(1);
            copySpeechDetails(&maneuverPlan, other, other);
            memcpy(speechSymbols, maneuver->m_symbols, sizeof(maneuver->m_symbols));
        } else if (vehicleSettings->m_mode == 2) {
            buildPlain(&job, isForced, isNow, 0, maneuver, other);
            job.repeat(1);
        } else if (maneuver->m_kind != 23) {
            announceManeuver(&job, &data, isNow, isMain, maneuver, other, &following);
            job.repeat(1);
        }
    }
    switch (maneuver->m_kind) {
    case 21:
        phrase = 82;
        goto turnAround;
    case 14:
        phrase = 52;
        goto turnAround;
    case 8:
        phrase = 56;
    turnAround:
        if (isTurnAroundSpoken(currentProfile())) {
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
            announcement = 23;
        } else {
            if (isNow) {
                isUnspoken = isForced;
                if (!isForced)
                    job.clear();
            }
            announcement = 1;
        }
        break;
    case 20:
        phrase = 76;
    exit:
        if (isExitSpoken(currentProfile())) {
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
            announcement = 43;
        } else {
            if (isNow) {
                isUnspoken = isForced;
                if (!isForced)
                    job.clear();
            }
            announcement = 1;
        }
        break;
    case 2:
        if (!maneuver->m_side)
            rgTrace(&traceSpeech, s_turnWithoutSide);
        spoken = (short)buildAnnouncement(&job, isNow, 6, &data);
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 17:
        phrase = 64;
        goto ferry;
    case 18:
        phrase = 68;
        if (maneuver->m_side == 3)
            phrase = 69;
    ferry:
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 5:
        phrase = 15;
        if (maneuver->m_side == 3) {
            phrase = 16;
        } else if (!maneuver->m_side) {
            rgTrace(&traceSpeech, s_driveWithoutSide);
            phrase = 16;
        }
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 6:
        if (isNow) {
            phrase = 23;
            if (maneuver->m_side == 3) {
                phrase = 24;
            } else if (!maneuver->m_side) {
                rgTrace(&traceSpeech, s_followWithoutSide);
                break;
            }
            if (!readStreet(maneuver->m_first, maneuver->m_last, &data.m_record))
                clearRecord((SSegmentRecord *)&data.m_record);
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        }
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 11:
        if (!job.isStarted()) {
            SManeuverRecord *next = 0;
            if (other && other->m_isStraight > 0 && !other->m_664[1])
                next = other;
            buildPair(&job, maneuver, next);
            job.repeat(1);
        }
        spoken = (short)buildAnnouncement(&job, isNow, 48, &data);
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 7:
        if (maneuver->m_turn == 23) {
            data.m_phase[1] = 0;
            if (buildSentence(&job, isNow, 21, &data))
                spoken = 1;
        } else {
            if (isMotorwayPaired) {
                SManeuverRecord *next = 0;
                if ((other && other->m_isStraight > 0 && isOnMotorway(next = other)) || isOnMotorway(maneuver))
                    buildPair(0, maneuver, next);
            }
            spoken = (short)buildAnnouncement(&job, isNow, 31, &data);
        }
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 9:
        phrase = 40;
        rgTrace(&traceSpeech, s_turnAround);
        if (isForced)
            goto turning;
        break;
    case 10:
        phrase = 44;
    turning:
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        announcement = 24;
        break;
    case 1:
        spoken = (short)buildAnnouncement(&job, isNow, 1, &data);
        announcement = turnPhrase(maneuver, 1, 0);
        break;
    case 23:
        if (isNow && isDriverBusy(phraseDriver()))
            isNow = 0;
        switch (guidanceState.m_status) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 12 ... 16:
            spoken = -1;
            break;
        case -1:
            spoken = (short)buildAnnouncement(&job, isNow, 97, &data);
            announcement = 25;
            break;
        case 4:
            spoken = -1;
            break;
        case -2:
            phrase = 101;
            goto turnAround;
        case -3:
            phrase = 105;
            goto exit;
        case 5:
        case 7 ... 10:
            if (isNow) {
                buildDistance(&job, isNow, maneuver->m_phase, 0);
                setPriority(priorityOf(maneuver), 4);
            }
            announcement = 1;
            if (isMain)
                muteSpeech();
            spoken = 1;
            break;
        case 11:
            spoken = -1;
            break;
        }
        if (areBoth(isMain != 0, !announcement))
            announcement = 1;
        break;
    case 12:
        spoken = (short)buildAnnouncement(&job, isNow, 113, &data);
        announcement = 1;
        if (isMain)
            muteSpeech();
        break;
    case 13:
        spoken = (short)buildAnnouncement(&job, isNow, 121, &data);
        announcement = 1;
        if (isMain)
            muteSpeech();
        break;
    case 19:
        spoken = (short)buildAnnouncement(&job, isNow, 117, &data);
        announcement = 1;
        if (isMain)
            muteSpeech();
        break;
    case 16:
        spoken = (short)buildAnnouncement(&job, isNow, 125, &data);
        announcement = 1;
        if (isMain)
            muteSpeech();
        break;
    case 3:
        announcement = 1;
        if (isMain)
            muteSpeech();
        if (isNow)
            spoken = buildStreet(&job, &currentSegment);
        break;
    case 0:
    case 15:
    case 22:
        rgTrace(&traceSpeech, s_unknown);
        break;
    case 28:
        if (isNetworkLeavingAllowed(currentOptions())) {
            spoken = (short)buildAnnouncement(&job, isNow, 140, &data);
            announcement = 1;
            announcementState.m_options |= 8;
        }
        break;
    case 29:
        if (isNetworkLeavingAllowed(currentOptions())) {
            spoken = (short)buildAnnouncement(&job, isNow, 143, &data);
            announcement = 1;
            announcementState.m_options |= 8;
        }
        break;
    case 30:
        if (isNetworkLeavingAllowed(currentOptions())) {
            if (buildAnnouncement(&job, isNow, 144, &data))
                spoken = 1;
            else
                job.clear();
            announcement = 1;
            announcementState.m_options |= 8;
        }
        break;
    }
    if (systemSettings[3] != 1 && !((flags >> 2) & 1)) {
        calculateManeuverLanes(guidanceList(), maneuver, other);
        if (isOnElement(maneuverWay(maneuver), currentElement)
            && (maneuver->m_laneCount <= 1 || areBoth(maneuver->m_kind != 7, maneuver->m_kind != 11))) {
            const int way = wayId(maneuverWay(maneuver));
            rgTrace(&traceInfo, s_laneInfo, maneuver->m_id, way);
            setLaneInfo(displayData(), maneuverWay(maneuver));
        }
    }
    if (isMain) {
        if (isSymbolShown) {
            if ((unsigned int)announcement > 1)
                announcementState.m_32 = 40;
            announcement = 1;
        }
        if (isMain)
            readDoubleTurn(maneuver, other, &announcement);
        if (announcement)
            announcementState.m_phase = announcement;
        else
            announcementState.m_phase = 1;
    }
    if (isNow) {
        if (areBoth(isForced != 0, spoken <= 0) || isUnspoken) {
            if (!(short)(isUnspoken | spoken))
                rgTrace(&traceSpeech, s_nothingToSay);
            buildStreet(&job, &currentSegment);
        }
    }
    if (isNow) {
        if (spoken > 0)
            isSpeechPending = 0;
        countTurnAround(maneuver);
        if (maneuver && !isLast(maneuver)) {
            if (!segment(&maneuver->m_next)->m_id)
                speechOutput->speakSegment(maneuver->m_to.m_twid);
            else
                speechOutput->speakSegment(segment(&maneuver->m_next)->m_id);
        }
        if (!speechOutput->isPhaseSpoken(0))
            speechOutput->speakDistance(data.m_side, 0);
        speechOutput->speakTurn(data.m_phase[0]);
        speechOutput->speakLane(data.m_phase[1]);
        speechOutput->speakStreet(data.m_street, 0);
        speechOutput->setPhrase(data.m_distance);
        speechOutput->speakSignpost(data.m_signpost);
        speechOutput->speakRoad(data.m_road > 0 ? data.m_road : 0, 0);
        speechOutput->speakExit(data.m_record.m_id, 0);
        speechOutput->spell(roadPrefix(&data.m_record));
        speechOutput->speakPrefix(roadLetter(&data.m_record, 2));
        speechOutput->speakStreetNumber(roadNumber(&data.m_record));
        speakSymbols(speechSymbols);
        speechOutput->speakStreetKind((((const unsigned int *)&data.m_record)[1] >> 16) & 7);
        speechOutput->setWaypoint(isWaypoint(maneuver));
        job.repeat(1);
        job.start();
        int time = announcementTime();
        if (time > 0)
            speechOutput->finishAt(timeNow() + time / 10);
        continueOutput(2414);
    }
    if (isMain) {
        markSpoken(maneuver);
        startSpeech();
    }
    wasTurnAround = 0;
    const int isSpoken = spoken != 0;
    short result;
    if (announcement)
        result = isSpoken | 2;
    else
        result = isSpoken;
    traceResult(s_name, flags, result);
    return result;
}
