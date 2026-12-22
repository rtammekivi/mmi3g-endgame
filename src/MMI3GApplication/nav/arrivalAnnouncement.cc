/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CSpeechJobC1Ev=0x082d2d9c */
#pragma interface
#include "ISpeechOutput.h"
#include "rgTrace.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CSpeechJob {
public:
    CSpeechJob();

    void repeat(int part) __asm__("FUN_082d2ed0");
    int start() __asm__("FUN_082d3110");

    char m_0[528];
};

struct SArrivalTime {
    char m_0[2];
    signed char m_minute;
    signed char m_hour;
};

struct SAnnouncement {
    int m_phrase;
    int m_4[72];
    int m_timeFormat;
    const SArrivalTime *m_arrival;
    int m_300[4];
};

extern const char s_invalidTime[] __asm__("s_094611e8");

int isTimeValid() __asm__("FUN_08e84320");
int timeFormat() __asm__("FUN_08e84e04");
int announcementPhrase() __asm__("FUN_082a4758");
int buildMainAnnouncement(CSpeechJob *job, int part, int announcement, const SAnnouncement *data, int isComplete) __asm__("FUN_082a5660");
int announcementTime() __asm__("FUN_082b5a98");
int timeNow() __asm__("FUN_082ad058");
void continueOutput(int delay) __asm__("FUN_082a603c");
short zfsage_uhrzeit_ankunft(const SArrivalTime *arrival) __asm__("FUN_082a6974");

short zfsage_uhrzeit_ankunft(const SArrivalTime *arrival)
{
    if (!isTimeValid()) {
        rgTrace(&traceWarning, s_invalidTime);
        return 0;
    }
    SAnnouncement data;
    memset(&data, 0, sizeof(data));
    data.m_timeFormat = timeFormat();
    data.m_arrival = arrival;
    data.m_phrase = announcementPhrase();
    CSpeechJob job;
    speechOutput->stop();
    speechOutput->speakHour(data.m_arrival->m_hour);
    speechOutput->speakMinute(data.m_arrival->m_minute);
    if (buildMainAnnouncement(&job, 1, 54, &data, 1)) {
        job.repeat(0);
        job.repeat(1);
    }
    int time = announcementTime();
    if (time > 0)
        speechOutput->finishAt(timeNow() + time / 10);
    continueOutput(781);
    return job.start();
}
