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
    int m_4[78];
};

struct SAnnouncementState {
    int m_0[7];
    int m_phase;
};

struct SSpeechDriver;

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern char isTestMode __asm__("d_09a5b280");
extern char isTestRoute __asm__("d_09cb86f1");
extern char isSpeechPending __asm__("d_09cb3f5c");

void startSpeech() __asm__("FUN_082a4740");
SSpeechDriver *speechDriver() __asm__("FUN_082d2d1c");
int isDriverBusy(SSpeechDriver *driver) __asm__("FUN_082a4440");
int announcementPhrase() __asm__("FUN_082a4758");
int isEmpty(CSpeechJob *job) __asm__("FUN_082d2fb8");
int buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
void resetSpeech() __asm__("FUN_082a7b84");
void announceTarget(unsigned int kind, int isReached, int isNamed) __asm__("FUN_082a84d4");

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
