/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CSpeechJobC1Ev=0x082d2d9c */
#pragma interface
#include "ISpeechOutput.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CSpeechJob {
public:
    CSpeechJob();

    int start() __asm__("FUN_082d3110");
    void raise()
    {
        if (m_isUsed)
            m_isUsed = 1;
    }

    int m_0[3];
    char m_isUsed;
    char m_13[515];
};

struct SAnnouncement {
    int m_phrase;
    int m_4[61];
    int m_side;
    int m_252[16];
};

struct SAnnouncementState {
    int m_0[7];
    int m_phase;
};

struct SDestination {
    int m_phase;
    int m_kind;
};

struct SSpeechDriver;
struct SRouteTarget;

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern char isTestMode __asm__("d_09a5b280");
extern char isTestRoute __asm__("d_09cb86f1");
extern char isSpeechPending __asm__("d_09cb3f5c");
extern SDestination destination __asm__("d_09cb8888");
extern char isSideEnabled __asm__("d_09a5b27f");

void startSpeech() __asm__("FUN_082a4740");
SSpeechDriver *speechDriver() __asm__("FUN_082d2d1c");
int isDriverBusy(SSpeechDriver *driver) __asm__("FUN_082a4440");
int announcementPhrase() __asm__("FUN_082a4758");
int isEmpty(CSpeechJob *job) __asm__("FUN_082d2fb8");
int buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int buildMainAnnouncement(CSpeechJob *job, int part, int announcement, const SAnnouncement *data, int isComplete) __asm__("FUN_082a5660");
int isOptionEnabled(int option) __asm__("FUN_082ac320");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
int hasSide(SRouteTarget *target) __asm__("FUN_082cc0a8");
int targetSide(SRouteTarget *target) __asm__("FUN_082cc0be");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
void resetSpeech() __asm__("FUN_082a7b84");
void announceTarget(unsigned int kind, int isReached, int isNamed) __asm__("FUN_082a84d4");
void announceDestination(int kind) __asm__("FUN_082a86c0");

static inline int isEither(int isFirst, int isSecond)
{
    if (isFirst)
        return 1;
    if (isSecond)
        return 1;
    return 0;
}

void announceTarget(unsigned int kind, int isReached, int isNamed)
{
    startSpeech();
    if ((kind & 1) && !isDriverBusy(speechDriver()) && isEither(isReached, isNamed)) {
        SAnnouncement data;
        CSpeechJob job;
        memset(&data, 0, sizeof(data));
        data.m_phrase = announcementPhrase();
        if (isReached) {
            speechOutput->stop();
            speechOutput->setPhrase(data.m_phrase);
            buildSentence(&job, 1, 15, &data);
            job.raise();
            speechOutput->setLast(1);
            continueOutput(1084);
        }
        speechOutput->stop();
        speechOutput->setPhrase(data.m_phrase);
        if (isNamed) {
            int announcement = 16;
            if (!isReached && isTestMode) {
                if (isTestRoute)
                    data.m_phrase = 4;
                else
                    data.m_phrase = 3;
                announcement = 15;
                speechOutput->setPhrase(data.m_phrase);
            }
            isEmpty(&job);
            buildSentence(&job, 1, announcement, &data);
        }
        job.start();
        int time = announcementTime();
        if (time > 0)
            speechOutput->finishAt(timeNow() + time / 10);
        speechOutput->setLast(1);
        continueOutput(1124);
        isSpeechPending = 0;
    }
    if ((kind >> 1) & 1) {
        resetSpeech();
        announcementState.m_phase = 32;
    }
}

void announceDestination(int kind)
{
    int speak = 0;
    startSpeech();
    if ((kind & 1) && !isDriverBusy(speechDriver()))
        speak = 1;
    int reset = kind & 2;
    if (reset) {
        resetSpeech();
        announcementState.m_phase = 31;
    }
    if (!speak)
        return;
    SAnnouncement data;
    CSpeechJob job;
    int announcement = 0;
    int followUp = 0;
    speechOutput->stop();
    memset(&data, 0, sizeof(data));
    data.m_phrase = announcementPhrase();
    isSpeechPending = 0;
    switch (destination.m_kind) {
    case 2:
    case 3:
    case 5:
    case 10:
        if (isSideEnabled && isOptionEnabled(2) && hasSide(currentTarget()))
            followUp = 71;
    case -3:
    case -2:
    case -1:
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        announcement = 15;
        break;
    default:
        break;
    }
    if (!announcement)
        announcement = 15;
    if (announcement > 0)
        buildMainAnnouncement(&job, 1, announcement, &data, 1);
    int time = announcementTime();
    if (time > 0)
        speechOutput->finishAt(timeNow() + time / 10);
    speechOutput->setPhrase(data.m_phrase);
    speechOutput->setLast(1);
    continueOutput(1033);
    if (followUp) {
        speechOutput->stop();
        if (followUp == 71) {
            data.m_side = targetSide(currentTarget()) ? 2 : 1;
            speechOutput->speakDistance(data.m_side, 0);
        }
        buildMainAnnouncement(&job, 1, followUp, &data, 1);
        speechOutput->setPhrase(data.m_phrase);
        speechOutput->setLast(1);
        continueOutput(1048);
    }
    job.start();
}
