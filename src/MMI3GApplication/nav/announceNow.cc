/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN10CSpeechJobC1Ev=0x082d2d9c */
#pragma interface
#include "ISpeechOutput.h"
#include "maneuverRecord.h"
#include "rgTrace.h"

class CSpeechJob {
public:
    CSpeechJob();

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

struct SGuidanceOptions;
struct SGuidanceList;
struct SDisplayData;

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern int systemSettings[] __asm__("d_098749e8");
extern char isTurnShort __asm__("d_098749b0");
extern char isSpeechPending __asm__("d_09cb3f5c");
extern char wasTurnAround __asm__("d_09cb88b0");
extern int currentElement __asm__("d_09cafe60");

extern const char s_start[] __asm__("s_0946155c");
extern const char s_number[] __asm__("s_09461570");
extern const char s_curveWithoutSide[] __asm__("s_094615a0");
extern const char s_turnWithoutSide[] __asm__("s_094615c0");
extern const char s_driveWithoutSide[] __asm__("s_094615f8");
extern const char s_noDestination[] __asm__("s_09461624");
extern const char s_unknown[] __asm__("s_09461648");
extern const char s_laneInfo[] __asm__("s_0946151c");
extern const char s_name[] __asm__("s_0946166c");

CSpeechDriver *speechDriver() __asm__("FUN_0829b6c8");
int announceMain(int direction, int isAnyCase, SManeuverRecord *maneuver, SManeuverRecord *next) __asm__("FUN_082a8af8");
void muteSpeech() __asm__("FUN_082a4bc8");
int isMessageNumber(short number) __asm__("FUN_082abfe4");
int isTurnAllowed(const SManeuverRecord *maneuver) __asm__("FUN_0828b52c");
int speakPhraseVariant(CSpeechJob *job, int part, int phrase, int gender, int number) __asm__("FUN_082a55f8");
int buildPlain(CSpeechJob *job, int isPlain, int part, int isMain, SManeuverRecord *maneuver, SManeuverRecord *other) __asm__("FUN_082a570c");
int buildAnnouncement(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a55b4");
int buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int readStreet(int first, int last, SStreetRecord *record) __asm__("FUN_082a4c4c");
const char *maneuverFlags(const SManeuverRecord *maneuver) __asm__("FUN_0828c430");
int hasFlag(const char *flags, int flag) __asm__("FUN_0828b5a4");
const short *turnAngle(const SManeuverRecord *maneuver) __asm__("FUN_0821e948");
void selectLane(SAnnouncement *data, SManeuverRecord *maneuver) __asm__("FUN_082a4e54");
int startOffroad(int distance) __asm__("FUN_082b45a4");
void *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(void *options) __asm__("FUN_0829acf0");
void setAnnounced(int isAnnounced) __asm__("FUN_082b4134");
void setExitAnnounced(int isAnnounced) __asm__("FUN_082b4150");
SGuidanceOptions *navigationOptions() __asm__("FUN_0829ad48");
void announceExit(SGuidanceOptions *options) __asm__("FUN_082a4242");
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
int announceNow(unsigned int flags, SManeuverRecord *maneuver, SManeuverRecord *other) __asm__("FUN_082aa088");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int areBoth(int first, int second)
{
    return first & second;
}

int announceNow(unsigned int flags, SManeuverRecord *maneuver, SManeuverRecord *other)
{
    SAnnouncement data;
    int announcement = 0;
    speechDriver()->prepare(maneuver, other);
    int isNow = flags & 1;
    int isMain = flags & 2;
    int result = 0;
    if (isNow)
        rgTrace(&traceDebug, s_start, isNow, isMain);
    if (isMain) {
        result = (short)announceMain(2, 0, maneuver, other);
        announcementState.m_isMainSpoken = 1;
        isMain = 0;
        if (wasTurnAround)
            muteSpeech();
    }
    if (isNow) {
        isSpeechPending = 0;
        fillAnnouncement(&data, maneuver);
        if (data.m_record.m_isNumbered && !isMessageNumber(data.m_record.m_number)) {
            rgTrace(&traceInfo, s_number, data.m_record.m_name);
            memset(&data.m_record, 0, sizeof(data.m_record));
            if (maneuver->m_announcement == 20)
                maneuver->m_announcement = 0;
        }
    }
    int isPlain = 0;
    int variant = 0;
    switch (maneuver->m_announcement) {
    case 13:
        variant = 116;
        break;
    case 14:
        variant = 124;
        break;
    default:
        if (isLast(maneuver))
            break;
        if (other->m_route == 4) {
            if (other->m_isStraight > 1) {
                isPlain = 1;
                break;
            }
            if (!isLast(other) && other->m_isStraight > 0 && (isTurnAllowed(other) || isTurnShort)) {
                isPlain = 1;
                break;
            }
        }
        if (maneuver->m_turn > 1) {
            if (maneuver->m_turn <= 19) {
                isPlain = 1;
                break;
            }
        }
        if (maneuver->m_turn == 23) {
            isPlain = 1;
            break;
        }
        if (maneuver->m_kind == 7 && maneuver->m_turn <= 1 && !(maneuver->m_from.m_attributes & 0x1c00) && other->m_route == 4
            && other->m_isStraight > 0 && (vehicleSettings->m_mode == 2 || other->m_663) && other->m_turn <= 1) {
            isPlain = 1;
            break;
        }
    }
    CSpeechJob job;
    speechOutput->stop();
    speechOutput->setNumbering(data.m_numbering);
    if (isEither(isPlain != 0, variant != 0) && isNow)
        job.m_isUsed = 2;
    if (variant)
        speakPhraseVariant(&job, isNow, variant, 0, 1);
    else if (isPlain)
        buildPlain(&job, isPlain, isNow, isMain, maneuver, other);
    job.repeat(1);
    switch (maneuver->m_kind) {
    case 10: {
        const int phrase = hasFlag(maneuverFlags(maneuver), 32) ? 46 : 45;
        buildAnnouncement(&job, isNow, phrase, &data);
        break;
    }
    case 9:
        buildAnnouncement(&job, isNow, 42, &data);
        break;
    case 7:
        buildAnnouncement(&job, isNow, 34, &data);
        break;
    case 1:
        if (!maneuver->m_side)
            rgTrace(&traceSpeech, s_curveWithoutSide);
        announcement = 3;
        if (isPlain)
            announcement = 2;
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 6:
        if (!areBoth(!maneuver->m_side, !isPlain)) {
            announcement = 27;
            if (maneuver->m_side == 3)
                announcement = 28;
            if (!readStreet(maneuver->m_first, maneuver->m_last, &data.m_record))
                clearRecord((SSegmentRecord *)&data.m_record);
            buildAnnouncement(&job, isNow, announcement, &data);
        }
        break;
    case 17:
        buildAnnouncement(&job, isNow, 66, &data);
        break;
    case 18:
        announcement = 72;
        if (maneuver->m_side == 3)
            announcement = 73;
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 8:
        announcement = 58;
    case 14:
        selectLane(&data, maneuver);
        if (!announcement)
            announcement = 54;
        goto turn;
    case 15:
        announcement = 62;
        goto turn;
    case 2:
        announcement = 8;
    turn:
        if (!maneuver->m_side)
            rgTrace(&traceSpeech, s_turnWithoutSide);
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 11:
        announcement = 50;
        goto drive;
    case 5:
        announcement = 19;
        if (isEither(maneuver->m_side == 0, maneuver->m_side == 3))
            announcement = 20;
    drive:
        if (!maneuver->m_side)
            rgTrace(&traceSpeech, s_driveWithoutSide);
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 20:
        announcement = 79;
        if (maneuver->m_side == 3)
            announcement = 80;
        if (maneuver->m_from.m_twid == maneuver->m_to.m_twid && *turnAngle(maneuver) == 180)
            announcement = 46;
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 21:
        announcement = 85;
        if (maneuver->m_side == 3)
            announcement = 86;
        buildAnnouncement(&job, isNow, announcement, &data);
        break;
    case 23: {
        int isSpoken = 0;
        switch (guidanceState.m_status) {
        case -2:
            isSpoken = buildAnnouncement(&job, isNow, 103, &data);
            break;
        case -3:
            isSpoken = buildAnnouncement(&job, isNow, 107, &data);
            break;
        case -1:
            isSpoken = buildAnnouncement(&job, isNow, 99, &data);
            break;
        case 0 ... 16:
            if (isNow) {
                isSpoken = buildSentence(&job, isNow, 15, &data);
                isSpeechPending = 0;
            }
            break;
        }
        if (isMain)
            announcementState.m_phase = 31;
        if (areBoth(!isSpoken, isNow))
            rgTrace(&traceWarning, s_noDestination);
        break;
    }
    case 12:
        buildAnnouncement(&job, isNow, 115, &data);
        break;
    case 19:
        buildAnnouncement(&job, isNow, 119, &data);
        break;
    case 13:
        buildAnnouncement(&job, isNow, 123, &data);
        break;
    case 16:
        buildAnnouncement(&job, isNow, 127, &data);
        break;
    case 3:
        if (isMain) {
            announcementState.m_phase = 1;
            muteSpeech();
        }
        if (isNow) {
            startOffroad(-1);
            speechOutput->stop();
        }
        break;
    case 28:
        if (isNetworkLeavingAllowed(currentOptions())) {
            buildAnnouncement(&job, isNow, 142, &data);
            buildSentence(&job, isNow, 12, &data);
            announcementState.m_options |= 8;
            setAnnounced(1);
            setExitAnnounced(1);
            announceExit(navigationOptions());
        }
        break;
    case 29:
        if (isNetworkLeavingAllowed(currentOptions())) {
            buildAnnouncement(&job, isNow, 143, &data);
            announcementState.m_options |= 8;
            muteSpeech();
        }
        break;
    case 30:
        if (isNetworkLeavingAllowed(currentOptions())) {
            buildAnnouncement(&job, isNow, 146, &data);
            announcementState.m_options |= 8;
            muteSpeech();
        }
        break;
    case 0:
    case 22:
        rgTrace(&traceError, s_unknown);
        break;
    }
    job.repeat(1);
    if (isNow) {
        countTurnAround(maneuver);
        speechOutput->speakDistance(data.m_side, 0);
        speechOutput->speakTurn(data.m_phase[0]);
        speechOutput->speakLane(data.m_phase[1]);
        speechOutput->speakStreet(data.m_street, 0);
        speechOutput->setPhrase(data.m_distance);
        speechOutput->speakSignpost(data.m_signpost);
        speechOutput->speakRoad(data.m_road > 0 ? data.m_road : 0, 0);
        speechOutput->speakExit(data.m_record.m_id, 0);
        if (maneuver && !isLast(maneuver)) {
            if (!segment(&maneuver->m_next)->m_id)
                speechOutput->speakSegment(maneuver->m_to.m_twid);
            else
                speechOutput->speakSegment(segment(&maneuver->m_next)->m_id);
        }
        if (job.start())
            result |= 1;
        int time = announcementTime();
        if (time > 0)
            speechOutput->finishAt(timeNow() + time / 10);
        continueOutput(4913);
    }
    if (variant) {
        speechOutput->stop();
        speakPhraseVariant(&job, isNow, variant, 0, 1);
        speechOutput->setLast(1);
        continueOutput(4921);
    }
    if (systemSettings[3] != 1 && !((flags >> 2) & 1)) {
        calculateManeuverLanes(guidanceList(), maneuver, other);
        if (isOnElement(maneuverWay(maneuver), currentElement)) {
            const int way = wayId(maneuverWay(maneuver));
            rgTrace(&traceInfo, s_laneInfo, maneuver->m_id, way);
            setLaneInfo(displayData(), maneuverWay(maneuver));
        }
    }
    if (isMain) {
        int announced = maneuver->m_announced;
        readDoubleTurn(maneuver, other, &announced);
        const int phase = announced;
        if (phase != maneuver->m_announced) {
            if ((flags >> 1) & 1)
                announcementState.m_phase = phase;
            if (flags & 6)
                maneuver->m_announced = phase;
        }
    }
    wasTurnAround = 0;
    traceResult(s_name, flags, result);
    return result;
}
