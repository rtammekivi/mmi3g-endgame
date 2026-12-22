/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#pragma interface
#include "ISpeechOutput.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

class CSpeechJob;
struct SRouteTarget;

struct SAnnouncement {
    int m_phrase;
    int m_4[61];
    int m_side;
    int m_252[3];
    int m_unit;
    int m_value;
    int m_272[11];
};

extern short announcementId __asm__("d_09cb05d8");
extern char isTestMode __asm__("d_09a5b27f");

int announcementPhrase() __asm__("FUN_082a4758");
int displayDistance(int distance, int *unit, int *value) __asm__("FUN_082afb00");
short buildSentence(CSpeechJob *job, int part, int announcement, const SAnnouncement *data) __asm__("FUN_082a56c8");
int startOutput(int kind) __asm__("FUN_082ac320");
void continueOutput(int delay) __asm__("FUN_082a603c");
SRouteTarget *currentTarget() __asm__("FUN_082cbf8c");
int isTargetLeft(SRouteTarget *target) __asm__("FUN_082cc0be");
short buildDistanceAnnouncement(CSpeechJob *job, int part, int distance, int isComplete) __asm__("FUN_082a6288");

short buildDistanceAnnouncement(CSpeechJob *job, int part, int distance, int isComplete)
{
    SAnnouncement data;
    if (!part)
        return 0;
    memset(&data, 0, sizeof(data));
    data.m_phrase = announcementPhrase();
    if (!displayDistance(distance, &data.m_unit, &data.m_value))
        return 0;
    if (data.m_value <= 0)
        return 0;
    announcementId = buildSentence(job, part, 20, &data);
    speechOutput->speakLane(data.m_value);
    speechOutput->speakTurn(data.m_unit);
    speechOutput->setPhrase(data.m_phrase);
    if (isTestMode) {
        startOutput(2);
        if (isComplete) {
            speechOutput->setLast(1);
            continueOutput(5867);
            speechOutput->stop();
            data.m_side = isTargetLeft(currentTarget()) ? 2 : 1;
            speechOutput->speakDistance(data.m_side, 0);
            buildSentence(job, part, 71, &data);
        }
    }
    return announcementId;
}
