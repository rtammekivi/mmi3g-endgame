/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CSpeechJobC1Ev=0x082d2d9c */
#pragma interface
#include "ISpeechOutput.h"

class CSpeechJob {
public:
    CSpeechJob();

    void repeat(int part) __asm__("FUN_082d2ed0");
    int start() __asm__("FUN_082d3110");

    char m_0[528];
};

struct SAnnouncement {
    int m_phrase;
    int m_exit;
    int m_8[60];
    int m_distance;
    int m_street;
    int m_256[2];
    int m_turn;
    int m_lane;
};

struct SSpeechState {
    int m_0[9];
    unsigned int m_flags;
};

extern SSpeechState speechState __asm__("d_09cb8d9c");

int buildAnnouncement(CSpeechJob *job, int part, unsigned int flags, int unused) __asm__("FUN_082a6288");
int buildTestAnnouncement(CSpeechJob *job, int part, unsigned int flags, int unused) __asm__("FUN_082a56c8");
int buildMainAnnouncement(CSpeechJob *job, int part, int announcement, const SAnnouncement *data, int isComplete) __asm__("FUN_082a5660");
short say(int announcement, const SAnnouncement *data) __asm__("FUN_082a6490");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
void *currentOptions() __asm__("FUN_0829ab84");
int isNetworkLeavingAllowed(void *options) __asm__("FUN_0829acf0");
void noteNetworkLeft() __asm__("FUN_082adb50");
int announceNetworkLeft(unsigned int flags, int isOffroad) __asm__("FUN_082a682c");
void startSpeech() __asm__("FUN_082a4740");
short announce(unsigned int flags) __asm__("FUN_082a63c8");

short announce(unsigned int flags)
{
    CSpeechJob job;
    speechOutput->stop();
    if (!buildAnnouncement(&job, 1, flags, 0))
        return 0;
    job.repeat(0);
    job.repeat(1);
    int time = announcementTime();
    if (time > 0)
        speechOutput->finishAt(timeNow() + time / 10);
    continueOutput(1264);
    return job.start();
}

int announceNetworkLeft(unsigned int flags, int isOffroad)
{
    if (isNetworkLeavingAllowed(currentOptions()) && (flags & 1)) {
        CSpeechJob job;
        speechOutput->stop();
        buildTestAnnouncement(&job, 1, 70, 0);
        if (isOffroad) {
            buildTestAnnouncement(&job, 1, 12, 0);
            speechState.m_flags |= 8;
        }
        startSpeech();
        job.start();
        int time = announcementTime();
        if (time > 0)
            speechOutput->finishAt(timeNow() + time / 10);
        speechOutput->setLast(1);
        continueOutput(890);
        noteNetworkLeft();
    }
    return 0;
}

short say(int announcement, const SAnnouncement *data)
{
    CSpeechJob job;
    speechOutput->stop();
    buildMainAnnouncement(&job, 1, announcement, data, 1);
    speechOutput->speakNumber(announcement);
    if (data) {
        speechOutput->speakDistance(data->m_distance, 0);
        speechOutput->speakTurn(data->m_turn);
        speechOutput->speakLane(data->m_lane);
        speechOutput->speakStreet(data->m_street, 0);
        speechOutput->setPhrase(data->m_phrase);
        speechOutput->speakExit(data->m_exit, 0);
    }
    int time = announcementTime();
    if (time > 0)
        speechOutput->finishAt(timeNow() + time / 10);
    speechOutput->setLast(1);
    continueOutput(5987);
    return job.start();
}
