/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CCrossingEntryC1Ev=0x0828af44 _ZN14CCrossingPartsC1Ev=0x082951a4 _ZN14CCrossingPartsD1Ev=0x0829475c */
#include "rgTrace.h"
#include "segmentPosition.h"

class CCrossingEntry {
public:
    CCrossingEntry();

    int twid() const __asm__("FUN_0828af6c");
    int angleTo(const CCrossingEntry &other) const __asm__("FUN_0828b110");
    const SSegmentPart *part() const __asm__("FUN_082943dc");
    int roadClass() const __asm__("FUN_08289a96");
    int roadForm() const __asm__("FUN_082a17d0");
    int roadType() const __asm__("FUN_082a17e2");

    SSegmentPart m_part;
};

class CCrossingParts {
public:
    CCrossingParts();
    ~CCrossingParts();

    unsigned int count() const __asm__("FUN_082947be");
    const CCrossingEntry *at(int index) const __asm__("FUN_082947d2");

    char m_0[680];
};

struct SSimulationOptions {
    void setStart(int twid) __asm__("FUN_0829a940");

    int m_0[2];
    int m_isSimulated;
};

enum { MAX_ANGLE = 45, DESTINATION_START = -3, GUIDANCE_OFFROAD = 3, ERROR_POSITION = -16 };

typedef int (*CrossingFilter)(const void *part);

struct SSkippedTwids {
    unsigned int m_count;
    int m_twids[32];
};

extern SSkippedTwids skippedTwids __asm__("d_09a32dac");
extern int currentDistance __asm__("d_09cafe54");
extern int savedDistance __asm__("d_09cb8884");
extern int guidanceState __asm__("d_09cafd3c");

extern const char s_prediction[] __asm__("s_09460d38");
extern const char s_expand[] __asm__("s_0945fdd0");
extern const char s_noTree[] __asm__("s_09460e18");
extern const char s_noBranch[] __asm__("s_09460d64");
extern const char s_firstSelected[] __asm__("s_09460d70");
extern const char s_noneSelected[] __asm__("s_09460d98");
extern const char s_stopped[] __asm__("s_09460dac");
extern const char s_skipped[] __asm__("s_0945fe1c");
extern const char s_moved[] __asm__("s_0945fe30");
extern const char s_clearError[] __asm__("s_0945fe60");
extern const char s_turned[] __asm__("s_09460e20");
extern const char s_newStart[] __asm__("s_09460e44");
extern const char s_simulation[] __asm__("s_09460e64");
extern const char s_storeError[] __asm__("s_0945fea0");
extern const char s_start[] __asm__("s_09460e84");
extern const char s_addError[] __asm__("s_09460ea4");
extern const char s_secondStart[] __asm__("s_09460eec");
extern const char s_positionError[] __asm__("s_09460dec");

int currentSpeed() __asm__("FUN_0829d4d4");
int remainingLength(int twid) __asm__("FUN_0829d470");
void predictDistance(int isPredicted, int *seconds, int *meters) __asm__("FUN_082a1a10");
int startSkipping(int twid, int length, int *remaining) __asm__("FUN_082a1998");
int skipTwid(int twid, int length, int *remaining, int *skipped) __asm__("FUN_082a19b4");
int isLaneVisible(const void *part) __asm__("FUN_0829bab0");
int readCrossing(int twid, CCrossingEntry *entry, CCrossingParts *parts, CrossingFilter filter) __asm__("FUN_08294414");
int readTwidPosition(int twid, SSegmentPosition *position) __asm__("FUN_0829bdb0");
void waitForStart(int seconds) __asm__("FUN_08ed6000");
int clearDestination(int number) __asm__("FUN_08ecb8b0");
int storeTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c84");
int addTwids(int number, int count, const int *twids) __asm__("FUN_08ed3c6c");
SSimulationOptions *simulationOptions() __asm__("FUN_0829a3ec");
int setStartVector(int start, int isPredicted, unsigned int minimumSkipped) __asm__("FUN_082a3bb4");

static inline int element(int twid)
{
    return twid & 0xffff7ffe;
}

static inline int direction(int twid)
{
    return twid & 1;
}

static inline int onewayMode(const SSegmentPosition &position)
{
    return ((unsigned int)position.m_part.m_attributes >> 3) & 3;
}

int setStartVector(int start, int isPredicted, unsigned int minimumSkipped)
{
    SSegmentPosition position;
    int second = 0;
    skippedTwids.m_count = 0;
    if (minimumSkipped || (isPredicted && currentSpeed())) {
        int seconds;
        int meters;
        predictDistance(isPredicted, &seconds, &meters);
        rgTrace(&traceInfo, s_prediction, element(start), direction(start), seconds, meters);
        bool isExpanded = false;
        int length = remainingLength(start);
        if (length < 0)
            length = 0;
        if ((currentDistance > 0 || savedDistance > 0) && currentSpeed() > 0 && (unsigned int)meters > (unsigned int)length)
            isExpanded = true;
        if (skippedTwids.m_count < minimumSkipped || isExpanded) {
            int twid = start;
            int remaining = meters;
            int skipped = 0;
            CCrossingEntry entry;
            CCrossingParts parts;
            rgTrace(&traceInfo, s_expand, element(start), direction(start), length, seconds, meters, currentSpeed());
            startSkipping(twid, length, &remaining);
            while (remaining > 0) {
                int isSkipped = 0;
                if (readCrossing(twid, &entry, &parts, isLaneVisible)) {
                    rgTrace(&traceInfo, s_noTree);
                    break;
                }
                switch (parts.count()) {
                case 0:
                    rgTrace(&traceInfo, s_noBranch);
                    break;
                case 1:
                    twid = parts.at(0)->twid();
                    isSkipped = skipTwid(twid, parts.at(0)->part()->m_length, &remaining, &skipped);
                    break;
                default:
                    for (unsigned int i = 0; i < parts.count(); i++) {
                        if (entry.roadClass() == parts.at(i)->roadClass() &&
                            entry.roadForm() == parts.at(i)->roadForm() &&
                            entry.roadType() == parts.at(i)->roadType() && parts.at(i)->angleTo(entry) < MAX_ANGLE) {
                            twid = parts.at(i)->twid();
                            isSkipped = skipTwid(twid, parts.at(i)->part()->m_length, &remaining, &skipped);
                            break;
                        }
                    }
                    if (skippedTwids.m_count < minimumSkipped) {
                        twid = parts.at(0)->twid();
                        isSkipped = skipTwid(twid, parts.at(0)->part()->m_length, &remaining, &skipped);
                        rgTrace(&traceInfo, s_firstSelected);
                    } else {
                        rgTrace(&traceInfo, s_noneSelected);
                    }
                    break;
                }
                if (!isSkipped) {
                    if (skipped)
                        rgTrace(&traceInfo, s_stopped, skipped, remaining);
                    break;
                }
            }
            if (skipped) {
                for (unsigned int i = 0; i < skippedTwids.m_count; i++)
                    rgTrace(&traceInfo, s_skipped, skippedTwids.m_twids[i]);
                rgTrace(&traceInfo, s_moved, skipped, element(twid), (bool)(twid & 1));
                start = twid;
            }
        }
    }
    if (readTwidPosition(start, &position)) {
        rgTrace(&traceSpeech, s_positionError);
        return ERROR_POSITION;
    }
    waitForStart(60);
    if (clearDestination(DESTINATION_START) < 0)
        rgTrace(&traceSpeech, s_clearError);
    if (onewayMode(position) - position.m_part.m_direction == 1 &&
        (currentSpeed() || simulationOptions()->m_isSimulated)) {
        rgTrace(&traceInfo, s_turned, start);
        start ^= 1;
        rgTrace(&traceInfo, s_newStart, start);
        if (simulationOptions()->m_isSimulated) {
            rgTrace(&traceInfo, s_simulation);
            simulationOptions()->setStart(start);
        }
    }
    if (guidanceState == GUIDANCE_OFFROAD) {
        bool isTwoWay = (position.m_part.m_attributes & 24) == 0 || (position.m_part.m_attributes & 24) == 24;
        if (isTwoWay)
            second = start ^ 1;
    }
    if (storeTwids(DESTINATION_START, 1, &start) < 0)
        rgTrace(&traceSpeech, s_storeError);
    rgTrace(&traceInfo, s_start, element(start), direction(start),
            onewayMode(position));
    if (second) {
        if (addTwids(DESTINATION_START, 1, &second) < 0)
            rgTrace(&traceSpeech, s_addError);
        rgTrace(&traceInfo, s_secondStart, element(second), direction(second));
    }
    return 0;
}
