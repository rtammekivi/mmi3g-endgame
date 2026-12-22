/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#pragma interface
#include "ISpeechOutput.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CSpeechJob {
public:
    void clear() __asm__("FUN_082d2d9c");

    int start() __asm__("FUN_082d3110");

    char m_0[528];
};

struct SAnnouncement {
    int m_0[2];
    short m_road;
    short m_10;
    int m_12[59];
    int m_side;
    int m_street;
    int m_256[15];
};

extern char isSpeechPending __asm__("d_09cb3f5c");

void startSpeech() __asm__("FUN_082a4740");
int speakPhrase(CSpeechJob *job, int part, int phrase, const SAnnouncement *data, int isComplete) __asm__("FUN_082a554c");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
void announceStreet(int announcement, int street, int side, short road, short exit) __asm__("FUN_082a60a8");

void announceStreet(int announcement, int street, int side, short road, short exit)
{
    CSpeechJob job;
    SAnnouncement data;
    startSpeech();
    memset(&data, 0, sizeof(data));
    data.m_side = side;
    data.m_street = street;
    data.m_road = road;
    speechOutput->stop();
    speechOutput->speakDistance(side, 0);
    speechOutput->speakStreet(street, 0);
    speechOutput->speakRoad(road < 0 ? 0 : road, 0);
    speechOutput->speakExitNumber(exit);
    job.clear();
    switch (announcement) {
    case 24:
        speakPhrase(&job, 1, 129, &data, 1);
        break;
    case 25:
        if (data.m_side == 3)
            speakPhrase(&job, 1, 131, &data, 1);
        else
            speakPhrase(&job, 1, 130, &data, 1);
        break;
    case 26:
        speakPhrase(&job, 1, 132, &data, 1);
        break;
    case 27:
        speakPhrase(&job, 1, 133, &data, 1);
        break;
    }
    job.start();
    int time = announcementTime();
    if (time > 0)
        speechOutput->finishAt(timeNow() + time / 10);
    continueOutput(6187);
    isSpeechPending = 0;
}
