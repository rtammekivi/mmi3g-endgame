/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "ISpeechOutput.h"
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SGuidanceState {
    int m_status[4];
    int m_mode;
};

struct SSpeechState {
    char m_0[28];
    int m_distance;
};

struct SSpeechDetails {
    char m_data[1160];
};

struct SManeuverState {
    char m_0[656];
    short m_laneCount;
    char m_658[4];
    signed char m_hasSignpost;
    char m_663[841];
    int m_maneuver;
    int m_1508;
    int m_type;
    char m_1516[10];
    short m_lane;
    char m_1528[552];
    SSpeechDetails m_speech;
    int m_distance;
};

struct SAnnouncementPlan {
    char m_0[258];
    short m_lane;
};

extern signed char isMostGuidance __asm__("d_09cb86f1");
extern SGuidanceState guidanceState __asm__("d_09cb8888");
extern SSpeechState speechState __asm__("d_09cb8d9c");
extern signed char wasTurnAround __asm__("d_09cb88b0");
extern signed char turnAroundCount __asm__("d_09cb88ae");
extern const char s_turnAroundCount[] __asm__("s_09461078");
extern const char s_turnAroundReset[] __asm__("s_0946109c");

int hasStreetName(const SManeuverState *state) __asm__("FUN_0821e930");
int laneAttributes(const SManeuverState *state) __asm__("FUN_082a421a");
int hasAttribute(int attributes, int attribute) __asm__("FUN_0828b3e2");

int isSignpostAnnounced(const SManeuverState *state) __asm__("FUN_082a41c0");
int announcementPhrase() __asm__("FUN_082a4758");
void copySpeechDetails(SSpeechDetails *target, const SManeuverState *state) __asm__("FUN_082a4a70");
void countTurnAround(const SManeuverState *state) __asm__("FUN_082a4be0");
void rememberDistance(unsigned int flags, SManeuverState *state, int distance, int roundedDistance) __asm__("FUN_082a4cd8");
void selectLane(SAnnouncementPlan *plan, const SManeuverState *state) __asm__("FUN_082a4e54");

int isSignpostAnnounced(const SManeuverState *state)
{
    int announced = 0;
    if (hasStreetName(state) && state->m_hasSignpost > 0)
        announced = 1;
    return announced;
}

int announcementPhrase()
{
    if (isMostGuidance && guidanceState.m_mode == 2)
        return 4;
    if (guidanceState.m_mode == 2)
        return 3;
    return isMostGuidance ? 2 : 1;
}

void copySpeechDetails(SSpeechDetails *target, const SManeuverState *state)
{
    if (target) {
        memset(target, 0, sizeof(*target));
        if (state)
            memcpy(target, &state->m_speech, sizeof(*target));
    }
}

void countTurnAround(const SManeuverState *state)
{
    if (state->m_maneuver == 9 || state->m_maneuver == 10) {
        if (wasTurnAround) {
            turnAroundCount++;
            rgTrace(&traceInfo, s_turnAroundCount, turnAroundCount);
        }
    } else {
        if (wasTurnAround)
            rgTrace(&traceInfo, s_turnAroundReset);
        turnAroundCount = 0;
    }
}

void rememberDistance(unsigned int flags, SManeuverState *state, int distance, int roundedDistance)
{
    if (state->m_type != 1)
        distance = roundedDistance;
    if ((flags >> 1) & 1)
        speechState.m_distance = distance;
    if (flags & 6)
        state->m_distance = distance;
}

extern signed char speechPending __asm__("d_09cb3f5c");

struct SSpeechBuffer {
    char m_data[528];
};

void initSpeechBuffer(SSpeechBuffer *buf) __asm__("FUN_082d2d9c");
int buildAnnouncement(SSpeechBuffer *buf, int mode, int announcement, int arg) __asm__("FUN_082a56c8");
void startSpeech() __asm__("FUN_082a4740");
int finishSpeechBuffer(SSpeechBuffer *buf) __asm__("FUN_082d3110");
int getSpeechDelay() __asm__("FUN_082b5a98");
int getCurrentTime() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
void sayAnnouncement(int announcement, int option) __asm__("FUN_082a6ab8");

void selectLane(SAnnouncementPlan *plan, const SManeuverState *state)
{
    short lane = state->m_lane + 1;
    short count = state->m_laneCount;
    if (count <= 0)
        count = 1;
    if (count < lane && !hasAttribute(laneAttributes(state), 4))
        plan->m_lane = count;
    else
        plan->m_lane = lane;
}

void sayAnnouncement(int announcement, int option)
{
    SSpeechBuffer buf;
    initSpeechBuffer(&buf);
    speechOutput->stop();
    buildAnnouncement(&buf, 1, announcement, 0);
    startSpeech();
    finishSpeechBuffer(&buf);
    int delay = getSpeechDelay();
    if (delay > 0)
        speechOutput->finishAt(getCurrentTime() + delay / 10);
    if (option)
        speechOutput->setLast(1);
    speechOutput->setPhrase(announcementPhrase());
    continueOutput(556);
    speechPending = 0;
}
