/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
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

struct SGuidanceList;
struct SDisplayData;

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern int systemSettings[] __asm__("d_098749e8");
extern char isSpeechPending __asm__("d_09cb3f5c");
extern char wasTurnAround __asm__("d_09cb88b0");
extern int currentElement __asm__("d_09cafe60");

extern int maneuverPlan __asm__("d_09cb8914");
extern char speechSymbols[] __asm__("d_09cb8918");
extern CRGSegInfo currentSegment __asm__("d_09cafd44");

extern const char s_laneInfo[] __asm__("s_0946151c");

extern const char s_mainStart[] __asm__("s_094613f0");
extern const char s_mainNumber[] __asm__("s_09461408");
extern const char s_targetChanged[] __asm__("s_09461434");
extern const char s_nothingSaid[] __asm__("s_09461490");
extern const char s_noTarget[] __asm__("s_094614c0");
extern const char s_mainUnknown[] __asm__("s_094614e4");
extern const char s_noTurnTo[] __asm__("s_09461508");
extern const char s_mainName[] __asm__("s_09461550");

extern char areLanesLimited __asm__("d_098749a5");
extern char isLaneCountChecked __asm__("d_098749a9");
extern char isForkSpoken __asm__("d_098749aa");
extern char isTurnRepeated __asm__("d_098749bd");
extern char isTestMode __asm__("d_09a5b27f");
extern short currentHeading __asm__("d_09cafd24");
extern int currentDistance __asm__("d_09cafe54");
extern int announcedPhase __asm__("d_09cb8dc4");
extern short targetAngle __asm__("d_09cb8df0");
struct SNavPoint;
extern SNavPoint currentPoint __asm__("d_09cafd28");

struct SRouteList;
struct SRouteTarget;
struct SPriority;
struct SSpeechDriver;

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
CSpeechDriver *speechDriver() __asm__("FUN_0829b6c8");
void muteSpeech() __asm__("FUN_082a4bc8");
int isMessageNumber(short number) __asm__("FUN_082abfe4");
int buildPlain(CSpeechJob *job, int isPlain, int part, int isMain, SManeuverRecord *maneuver,
               SManeuverRecord *other) __asm__("FUN_082a570c");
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
void calculateManeuverLanes(SGuidanceList *list, SManeuverRecord *maneuver,
                            SManeuverRecord *next) __asm__("FUN_082c4a24");
const void *maneuverWay(const SManeuverRecord *maneuver) __asm__("FUN_082a4208");
int isOnElement(const void *way, int element) __asm__("FUN_082869a4");
int wayId(const void *way) __asm__("FUN_082866f2");
SDisplayData *displayData() __asm__("FUN_082a7b24");
void setLaneInfo(SDisplayData *display, const void *way) __asm__("FUN_082a43dc");
void readDoubleTurn(const SManeuverRecord *first, const SManeuverRecord *second,
                    int *announcement) __asm__("FUN_082a4d78");
void traceResult(const char *caller, int flags, int result) __asm__("FUN_082a5270");
void resetSpeech() __asm__("FUN_082a7b84");
void planManeuvers(SAnnouncement *data, SManeuverRecord *maneuver, int isNew) __asm__("FUN_082a897c");
void setTarget(const SManeuverRecord *maneuver) __asm__("FUN_082a49b4");
void copySpeechDetails(int *plan, const SManeuverRecord *maneuver,
                       const SManeuverRecord *other) __asm__("FUN_082a4a70");
short announceManeuver(CSpeechJob *job, SAnnouncement *data, int part, int isNow, SManeuverRecord *maneuver,
                       SManeuverRecord *other, int *announcement) __asm__("FUN_082a5ab8");
SSpeechDriver *phraseDriver() __asm__("FUN_082d2d1c");
int isDriverBusy(SSpeechDriver *driver) __asm__("FUN_082a4440");
int buildDistance(CSpeechJob *job, int part, int phase, int unused) __asm__("FUN_082a6288");
SPriority *priorityOf(SManeuverRecord *maneuver) __asm__("FUN_0828c430");
void setPriority(SPriority *priority, int value) __asm__("FUN_0828b5d4");
int buildStreet(CSpeechJob *job, const CRGSegInfo *segment) __asm__("FUN_082a5d5c");
const char *roadPrefix(const SStreetRecord *road) __asm__("FUN_082abf08");
int roadLetter(const SStreetRecord *road, int part) __asm__("FUN_082ac860");
int roadNumber(const SStreetRecord *road) __asm__("FUN_082abfd0");
void speakSymbols(const char *symbols) __asm__("FUN_082a5530");
void markSpoken(SManeuverRecord *maneuver) __asm__("FUN_082a4a48");
void rememberSide(unsigned int flags, int side) __asm__("FUN_082a4d14");
void rememberLanes(unsigned int flags, int lanes) __asm__("FUN_082a4d58");
void rememberDistance(unsigned int flags, SManeuverRecord *maneuver, int distance,
                      int roundedDistance) __asm__("FUN_082a4cd8");
void forgetDistance(unsigned int flags) __asm__("FUN_082a4d34");
void selectLane(SAnnouncement *data, SManeuverRecord *maneuver) __asm__("FUN_082a4e54");
int maneuverAnnouncement(const SAnnouncement *data, const SManeuverRecord *maneuver) __asm__("FUN_082a5430");
void announceTarget(unsigned int flags, int isReached, int isNamed) __asm__("FUN_082a84d4");
int streetPhase(SManeuverRecord *maneuver, int kind) __asm__("FUN_0828bed4");
void markStarted(SManeuverRecord *maneuver) __asm__("FUN_0828b5e8");
SRouteList *routeList() __asm__("FUN_0829908c");
int isEntryAt(SRouteList *list, int element) __asm__("FUN_0829865c");
int profileKind() __asm__("FUN_082b9460");
const short *turnAngle(const SManeuverRecord *maneuver) __asm__("FUN_0821e948");
void *navigationOptions() __asm__("FUN_0829ad48");
int isPositionDriven(void *options) __asm__("FUN_082870e8");
void readTargetDirection(const SNavPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");
int headingDifference(short left, short right) __asm__("FUN_08e80d30");
int isFeatureOn(int feature) __asm__("FUN_082ac320");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
int isNamed(SRouteTarget *target) __asm__("FUN_082cc0a8");
int isSignpostAlone(void *options) __asm__("FUN_0829acb8");
int announceMain(unsigned int flags, int isForced, SManeuverRecord *maneuver,
                 SManeuverRecord *other) __asm__("FUN_082a8af8");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline void remember(unsigned int flags, SManeuverRecord *maneuver, int announcement)
{
    if ((flags >> 1) & 1)
        announcementState.m_phase = announcement;
    if (flags & 6)
        maneuver->m_announced = announcement;
}

static inline int isAhead(const SManeuverRecord *maneuver)
{
    return maneuver->m_route == 4 && maneuver->m_isStraight > 0;
}

static inline int limitedLanes(int lanes)
{
    return lanes > 3 ? 0 : lanes;
}

static inline int repeatedPhrase(CSpeechJob *job, SAnnouncement *data, int isNow, int isMain, SManeuverRecord *maneuver,
                                 int *phrase)
{
    *phrase = 0;
    if (isNow && isDriverBusy(phraseDriver()))
        isNow = 0;
    if (maneuver->m_isSpoken) {
        if (maneuver->m_announcement == 8)
            *phrase = 45;
        else if (maneuver->m_announcement == 9)
            *phrase = 46;
        else if (maneuver->m_announcement == 19)
            *phrase = 47;
    }
    if (!*phrase) {
        switch (maneuver->m_isSpoken) {
        default:
            return 0;
        case 1:
            *phrase = 48;
            break;
        case 2:
            *phrase = 49;
            break;
        case 3:
            *phrase = 50;
            if (isMain)
                announcementState.m_32 = 20;
            break;
        }
    }
    return buildSentence(job, isNow, *phrase, data);
}

static inline int turnPhraseAgain(CSpeechJob *job, SAnnouncement *data, int isNow, int isMain, int turn)
{
    int phrase;
    switch (turn) {
    case 1:
        phrase = 51;
        if (isMain)
            announcementState.m_32 = 12;
        break;
    case 2:
        phrase = 52;
        if (isMain)
            announcementState.m_32 = 10;
        break;
    case 3:
        phrase = 53;
        if (isMain)
            announcementState.m_32 = 11;
        break;
    default:
        return 0;
    }
    return buildSentence(job, isNow, phrase, data);
}

static inline int usedLanes(const SManeuverRecord *maneuver)
{
    return maneuver->m_laneCount > 0 ? maneuver->m_laneCount : 1;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int reachSide(unsigned int flags, int side)
{
    rememberSide(flags, side);
    return 1;
}

static inline int addSpoken(int isSpoken, int spoken)
{
    return (short)(isSpoken | spoken);
}

static inline void speakNext(const SManeuverRecord *maneuver, int isShown)
{
    if (maneuver) {
        if (isShown) {
            if (!segment(&maneuver->m_next)->m_id)
                speechOutput->speakSegment(maneuver->m_to.m_twid);
            else
                speechOutput->speakSegment(segment(&maneuver->m_next)->m_id);
            return;
        }
    }
    rgTrace(&traceInfo, s_noTurnTo);
}

static inline int isExit(const SManeuverPart *part)
{
    return part->m_restrictions & 128;
}

int announceMain(unsigned int flags, int isForced, SManeuverRecord *maneuver, SManeuverRecord *other)
{
    SAnnouncement data;
    int following = 0;
    int phrase;
    int isNow;
    short isBuilt;
    int lanes;
    int repeated;
    int isMain;
    int spoken;
    int isStarted;
    int isTarget;
    int isPairBuilt;
    int isRepeated = 0;
    speechDriver()->prepare(maneuver, other);
    isNow = flags & 1;
    isMain = flags & 2;
    spoken = 0;
    isStarted = 0;
    isTarget = 0;
    fillAnnouncement(&data, maneuver);
    if (isNow) {
        rgTrace(&traceDebug, s_mainStart, isNow, isMain, isForced);
        if (maneuver->m_kind == 23) {
            isTarget = 1;
            maneuver->m_isSpoken = 0;
            other->m_route = 0;
        }
        if (data.m_record.m_isNumbered && !isMessageNumber(data.m_record.m_number)) {
            rgTrace(&traceInfo, s_mainNumber, data.m_record.m_name);
            memset(&data.m_record, 0, sizeof(data.m_record));
            if (maneuver->m_announcement == 20)
                maneuver->m_announcement = 0;
        }
    }
    if (isMain) {
        resetSpeech();
        if (isAhead(other))
            announcementState.m_40[6] = other->m_to.m_twid;
        markSpoken(maneuver);
        isStarted = 1;
        if (!isLast(maneuver) && maneuver->m_turn > 1 && maneuver->m_turn <= 19) {
            copySpeechDetails(&maneuverPlan, other, other);
            memcpy(speechSymbols, maneuver->m_symbols, sizeof(maneuver->m_symbols));
        } else if (!maneuver->m_hasSignpost && other->m_hasSignpost && other->m_663 && isExit(&maneuver->m_to) &&
                   isExit(&other->m_from)) {
            copySpeechDetails(&maneuverPlan, other, other);
        } else {
            copySpeechDetails(&maneuverPlan, maneuver, other);
        }
        announcedPhase = maneuver->m_652;
    }
    if (isNow)
        isSpeechPending = 0;
    CSpeechJob job;
    speechOutput->stop();
    speechOutput->setNumbering(data.m_numbering);
    repeated = maneuver->m_repeatedTurn;
    if (repeated || (other && other->m_route == 4 && other->m_isStraight > 0 && !isLast(other) &&
                     (repeated = other->m_repeatedTurn)))
        isRepeated = 1;
    isBuilt = repeatedPhrase(&job, &data, isNow, isMain, maneuver, &following);
    if (isBuilt)
        job.repeat(1);
    isPairBuilt = 0;
    if (buildPlain(&job, isForced, isNow, isMain, maneuver, other))
        isPairBuilt = 1;
    job.repeat(1);
    if (!isTarget) {
        announceManeuver(&job, &data, isNow, isMain, maneuver, other, &following);
        job.repeat(1);
    }
    remember(flags, maneuver, maneuverAnnouncement(&data, maneuver));
    switch (maneuver->m_kind) {
    case 9:
        spoken = (short)buildAnnouncement(&job, isNow, 41, &data);
        muteSpeech();
        if (isTurnRepeated)
            announcementState.m_40[3] = -2;
        break;
    case 10:
        spoken = (short)buildAnnouncement(&job, isNow, 45, &data);
        rememberSide(flags, streetPhase(maneuver, 1));
        isMain = 0;
        break;
    case 8: {
        phrase = 53;
        selectLane(&data, maneuver);
        lanes = data.m_road;
        if (isEntryAt(routeList(), currentElement) || currentDistance <= maneuver->m_3320)
            phrase = 57;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberLanes(flags, lanes);
        isMain = 0;
        break;
    }
    case 14: {
        selectLane(&data, maneuver);
        lanes = data.m_road;
        spoken = (short)buildAnnouncement(&job, isNow, 53, &data);
        rememberLanes(flags, lanes);
        isMain = 0;
        break;
    }
    case 15:
        selectLane(&data, maneuver);
        spoken = (short)buildAnnouncement(&job, isNow, 61, &data);
        rememberLanes(flags, maneuver->m_laneCount);
        isMain = 0;
        break;
    case 21:
        phrase = 83;
        if (maneuver->m_side == 3)
            phrase = 84;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberLanes(flags, maneuver->m_laneCount);
        break;
    case 20:
        phrase = 77;
        if (maneuver->m_side == 3)
            phrase = 78;
        if (maneuver->m_from.m_twid == maneuver->m_to.m_twid && *turnAngle(maneuver) == 180)
            phrase = 45;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberSide(flags, data.m_phase[1]);
        break;
    case 2:
        if (maneuver->m_laneKind == 4) {
            phrase = 10;
            if (maneuver->m_side == 3)
                phrase = 11;
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
            rememberLanes(flags, 0);
        } else if (!profileKind() || maneuver->m_isGuided || maneuver->m_laneCount > 3) {
            spoken = (short)buildAnnouncement(&job, isNow, 7, &data);
            rememberSide(flags, data.m_phase[1]);
            if (areLanesLimited)
                rememberLanes(flags, limitedLanes(maneuver->m_laneCount));
            else
                rememberLanes(flags, maneuver->m_laneCount);
        } else {
            phrase = 12;
            switch (profileKind()) {
            case 2:
                data.m_phase[1] = 0;
            case 1:
                phrase = 13;
            }
            if (maneuver->m_laneCount > 1) {
                spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
                if (areLanesLimited)
                    rememberLanes(flags, limitedLanes(maneuver->m_laneCount));
                else
                    rememberLanes(flags, maneuver->m_laneCount);
            } else if (maneuver->m_isStraight > 0) {
                data.m_phase[1] = 0;
                spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
                rememberLanes(flags, 0);
            } else {
                spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
                rememberLanes(flags, 1);
            }
        }
        break;
    case 17:
        phrase = 65;
        goto ferry;
    case 18:
        phrase = 70;
        if (maneuver->m_side == 3)
            phrase = 71;
    ferry:
        if (maneuver->m_laneKind == 4)
            goto straight;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberSide(flags, data.m_phase[1]);
        break;
    case 11:
        spoken = (short)buildAnnouncement(&job, isNow, 49, &data);
        switch (maneuver->m_turn) {
        case 26:
            rememberLanes(flags, 1);
            rememberDistance(flags, maneuver, 50, 51);
            break;
        case 24:
            rememberLanes(flags, 1);
            rememberDistance(flags, maneuver, 14, 19);
            break;
        default:
            rememberDistance(flags, maneuver, 14, 19);
            break;
        }
        rememberSide(flags, data.m_phase[1]);
        break;
    case 5:
        if (maneuver->m_laneKind == 4)
            goto straight;
        phrase = 17;
        if (maneuver->m_side == 3)
            phrase = 18;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberSide(flags, data.m_phase[1]);
        break;
    case 6:
        if (isNow) {
            phrase = 25;
            if (maneuver->m_side == 3)
                phrase = 26;
            if (!readStreet(maneuver->m_first, maneuver->m_last, &data.m_record))
                clearRecord((SSegmentRecord *)&data.m_record);
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        }
        rememberSide(flags, data.m_phase[1]);
        break;
    case 7:
        phrase = maneuver->m_laneCount <= 1 ? 31 : 33;
        spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        rememberDistance(flags, maneuver, 13, 18);
        rememberLanes(flags, usedLanes(maneuver));
        data.m_road = usedLanes(maneuver);
        switch (maneuver->m_turn) {
        case 21:
            if (isForkSpoken) {
                rememberLanes(flags, 1);
                rememberDistance(flags, maneuver, 52, 53);
            }
            break;
        case 22:
            if (isForkSpoken) {
                rememberLanes(flags, 1);
                rememberDistance(flags, maneuver, 54, 55);
            }
            break;
        case 25:
            rememberLanes(flags, 1);
            rememberDistance(flags, maneuver, 13, 18);
            break;
        case 26:
            rememberLanes(flags, 1);
        case 11:
            rememberDistance(flags, maneuver, 50, 51);
            break;
        case 10:
            if (other && other->m_route == 4 && (!isLaneCountChecked || maneuver->m_laneCount <= 1)) {
                switch (other->m_turn) {
                case 21:
                    rememberDistance(flags, maneuver, 52, 53);
                    break;
                case 22:
                    rememberDistance(flags, maneuver, 54, 55);
                    break;
                case 23:
                case 26:
                    rememberLanes(flags, 1);
                case 11:
                    rememberDistance(flags, maneuver, 50, 51);
                    break;
                case 24:
                    rememberDistance(flags, maneuver, 56, 57);
                    break;
                }
            }
            break;
        case 24:
            rememberDistance(flags, maneuver, 56, 57);
            break;
        }
        break;
    case 1:
        if (maneuver->m_laneKind == 4) {
        straight:
            phrase = 5;
            if (maneuver->m_side == 3)
                phrase = 11;
            spoken = (short)buildAnnouncement(&job, isNow, phrase, &data);
        } else {
            spoken = (short)buildAnnouncement(&job, isNow, 2, &data);
            rememberSide(flags, data.m_phase[1]);
            rememberLanes(flags, maneuver->m_laneCount);
        }
        break;
    case 23: {
        if (isNow && isDriverBusy(phraseDriver()))
            isNow = 0;
        forgetDistance(flags);
        int status = guidanceState.m_status;
        if (isNetworkLeavingAllowed(currentOptions()) && isPositionDriven(navigationOptions())) {
            short heading;
            int distance;
            readTargetDirection(&currentPoint, &heading, &distance);
            if (distance > 0) {
                const int difference = headingDifference(heading, currentHeading);
                heading = difference;
                if (difference > 20) {
                    status = 0;
                    rgTrace(&traceInfo, s_targetChanged, guidanceState.m_status, status, targetAngle);
                }
            }
        }
        int isReached;
        int isFound = 0;
        switch (status) {
        case -1:
            spoken = (short)buildAnnouncement(&job, isNow, 98, &data);
            if (spoken && !data.m_phase[1])
                setPriority(priorityOf(maneuver), 8);
            remember(flags, maneuver, 30);
            isReached = reachSide(flags, data.m_phase[1]);
            isFound = 1;
            break;
        case -3:
            spoken = (short)buildAnnouncement(&job, isNow, 106, &data);
            if (spoken && !data.m_phase[1])
                setPriority(priorityOf(maneuver), 8);
            remember(flags, maneuver, 44);
            isReached = reachSide(flags, data.m_phase[1]);
            isFound = 1;
            break;
        case -2:
            spoken = (short)buildAnnouncement(&job, isNow, 102, &data);
            if (spoken && !data.m_phase[1])
                setPriority(priorityOf(maneuver), 8);
            remember(flags, maneuver, 33);
            isReached = reachSide(flags, data.m_phase[1]);
            isFound = 1;
            break;
        }
        if (!isFound) {
            isReached = 0;
            if (isTestMode && isFeatureOn(2) && isNamed(currentTarget()) &&
                (isEither((unsigned int)(status - 2) <= 1, status == 5) || status == 10))
                isReached = 1;
            spoken = addSpoken(buildDistance(&job, isNow, maneuver->m_phase, isReached), spoken);
            remember(flags, maneuver, 1);
            forgetDistance(flags);
        } else {
            if (areBoth(!spoken, isForced != 0)) {
                rgTrace(&traceWarning, s_nothingSaid);
                if (maneuver->m_phase < 200) {
                    announceTarget(flags, 0, 1);
                    spoken = 1;
                }
            }
            if (!isReached)
                rgTrace(&traceWarning, s_noTarget);
        }
        break;
    }
    case 12:
        spoken = (short)buildAnnouncement(&job, isNow, 114, &data);
        forgetDistance(flags);
        break;
    case 13:
        spoken = (short)buildAnnouncement(&job, isNow, 122, &data);
        forgetDistance(flags);
        break;
    case 19:
        spoken = (short)buildAnnouncement(&job, isNow, 118, &data);
        forgetDistance(flags);
        break;
    case 16:
        spoken = (short)buildAnnouncement(&job, isNow, 126, &data);
        forgetDistance(flags);
        break;
    case 3:
        forgetDistance(flags);
        if (isNow)
            spoken = buildStreet(&job, &currentSegment);
        break;
    case 0:
    case 22:
        rgTrace(&traceError, s_mainUnknown);
        if (isForced) {
            if (isNow)
                buildStreet(&job, &currentSegment);
        }
        break;
    case 28:
        if (isNetworkLeavingAllowed(currentOptions())) {
            spoken = (short)buildAnnouncement(&job, isNow, 141, &data);
            announcementState.m_options |= 8;
        }
        break;
    case 29:
        if (isNetworkLeavingAllowed(currentOptions())) {
            spoken = (short)buildAnnouncement(&job, isNow, 143, &data);
            forgetDistance(flags);
            announcementState.m_options |= 8;
        }
        break;
    case 30:
        if (isNetworkLeavingAllowed(currentOptions())) {
            if (buildAnnouncement(&job, isNow, 145, &data))
                spoken = 1;
            else
                job.clear();
            forgetDistance(flags);
            announcementState.m_options |= 8;
        }
        break;
    }
    if (isNow) {
        countTurnAround(maneuver);
        job.repeat(1);
        if (job.start()) {
            spoken = 1;
            markStarted(maneuver);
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
        speakSymbols(speechSymbols);
        speechOutput->speakStreetNumber((short)roadNumber(&data.m_record));
        speechOutput->speakStreetKind((((const unsigned int *)&data.m_record)[1] >> 16) & 7);
        int isShown = 1;
        if (!isLast(maneuver)) {
            if (data.m_signpost)
                if (*data.m_signpost)
                    isShown = 0;
            if (isSignpostAlone(currentOptions()))
                isShown = 0;
        }
        speakNext(maneuver, isShown);
        int time = announcementTime();
        if (time > 0)
            speechOutput->finishAt(timeNow() + time / 10);
        if (isRepeated)
            speechOutput->setLast(1);
        continueOutput(3460);
    }
    if (repeated) {
        speechOutput->stop();
        isBuilt = turnPhraseAgain(&job, &data, isNow, isMain, repeated);
        job.repeat(1);
        if (isBuilt)
            job.repeat(1);
        speechOutput->setLast(1);
        continueOutput(3480);
        if (isNow)
            job.start();
    }
    if (isPairBuilt && other->m_route == 4 && other->m_isStraight > 0)
        other->m_isStraight = 1;
    if ((flags & 6) == 2) {
        if (!isLast(maneuver) && maneuver->m_turn > 1 && maneuver->m_turn <= 19)
            planManeuvers(&data, other, 1);
        else
            planManeuvers(&data, maneuver, 1);
        setTarget(maneuver);
    }
    if (systemSettings[3] != 1 && !((flags >> 2) & 1)) {
        calculateManeuverLanes(guidanceList(), maneuver, other);
        if (isOnElement(maneuverWay(maneuver), currentElement) &&
            (maneuver->m_laneCount <= 1 || areBoth(maneuver->m_kind != 7, maneuver->m_kind != 11))) {
            const int way = wayId(maneuverWay(maneuver));
            rgTrace(&traceInfo, s_laneInfo, maneuver->m_id, way);
            setLaneInfo(displayData(), maneuverWay(maneuver));
        }
    }
    if (isMain) {
        int announced = maneuver->m_announced;
        readDoubleTurn(maneuver, other, &announced);
        if (announced != maneuver->m_announced)
            remember(flags, maneuver, announced);
    }
    wasTurnAround = 0;
    const int isSpoken = spoken != 0;
    short result;
    if (isStarted)
        result = isSpoken | 2;
    else
        result = isSpoken;
    traceResult(s_mainName, flags, result);
    return result;
}
