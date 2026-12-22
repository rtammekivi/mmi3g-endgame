/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SLanguageDriver;

struct SAnnouncementPlan {
    int m_0;
    char m_segment[244];
    char m_248[10];
    short m_part;
    char m_260[56];
};

struct SPlanetPoint {
    int m_x;
    int m_y;
};

extern bool isSpeechPending __asm__("d_09cb3f5c");
extern char currentSegment[] __asm__("d_09cafd44");
extern SLanguageDriver *activeLanguage __asm__("d_09a32e48");
extern char isOffroadSpeechOff __asm__("d_09cb81c5");
extern int offroadDistance __asm__("d_09cb8884");
extern int currentDistance __asm__("d_09cafe54");
extern SPlanetPoint currentPoint __asm__("d_09cafd28");

extern const char s_noLanguage[] __asm__("s_094613b4");
extern const char s_language[] __asm__("s_094613d4");
extern const char s_offroad[] __asm__("s_09464008");
extern const char s_offroadArrows[] __asm__("s_09464010");
extern const char s_noLanguageId[] __asm__("s_09461894");
extern const char s_badLanguageId[] __asm__("s_094618c4");
extern const char s_noDriver[] __asm__("s_094618fc");
extern const char s_noOldDriver[] __asm__("s_09461934");
extern const char s_driverChange[] __asm__("s_09461938");

const char *speechLanguage() __asm__("FUN_082d2d64");
int setLanguage(const char *language) __asm__("FUN_082abb38");
void resetSpeech() __asm__("FUN_082a7b84");
void startSpeech() __asm__("FUN_082a4740");
int say(int announcement, void *data) __asm__("FUN_082a6490");
int activateSpeech() __asm__("FUN_082a7c44");
int hasMessages(SLanguageDriver *driver, int part) __asm__("FUN_082aba58");
int speakPart(const char *text, int unused, unsigned int part, void *data) __asm__("FUN_082abe2c");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void leaveRoute() __asm__("FUN_082b41e8");
void setNewPhase(int phase) __asm__("FUN_0829c21c");
void sayAgain(int kind, int part, int isForced) __asm__("FUN_082a84d4");
int zfoffroad(int isStart) __asm__("FUN_082b422c");
void setRouteReady(int ready) __asm__("FUN_082b0624");
void readTargetDirection(const SPlanetPoint *point, short *heading, int *distance) __asm__("FUN_082a21fc");
int isLanguageAllowed(const char *language) __asm__("FUN_08e85974");
SLanguageDriver *findDriver(const char *language) __asm__("FUN_082abaf4");
void *languageListener() __asm__("FUN_082cc91c");
void notifyLanguage(void *listener, SLanguageDriver *driver) __asm__("FUN_082cca08");

int initSpeech() __asm__("FUN_082a8908");
void prepareSpeech(unsigned int flags) __asm__("FUN_082a7c74");
int speakSection(const char *text, int unused, unsigned short part, void *data) __asm__("FUN_082abe9c");
int startOffroad(int distance) __asm__("FUN_082b45a4");

int initSpeech()
{
    int result = 1;
    isSpeechPending = false;
    const char *language = speechLanguage();
    if (!language)
        rgTrace(&traceState, s_noLanguage);
    else
        rgTrace(&traceState, s_language, language);
    if (!setLanguage(language))
        result = 0;
    resetSpeech();
    return result;
}

void prepareSpeech(unsigned int flags)
{
    SAnnouncementPlan plan;
    startSpeech();
    if (flags & 1) {
        memset(&plan, 0, sizeof(plan));
        memcpy(plan.m_segment, currentSegment, sizeof(plan.m_segment));
        say(10, &plan);
        isSpeechPending = false;
    }
    if ((flags >> 1) & 1)
        activateSpeech();
}

int speakSection(const char *text, int unused, unsigned short part, void *data)
{
    if (part < 1 || part > 999)
        return 0;
    if (!hasMessages(activeLanguage, 0))
        return 0;
    if (!text)
        return 0;
    if (!speakPart(text, unused, part, data))
        return 0;
    return 1;
}

int startOffroad(int distance)
{
    short heading;
    setOptimizerState(s_offroad, 0);
    leaveRoute();
    setNewPhase(3);
    if (!isOffroadSpeechOff)
        sayAgain(1, 0, 1);
    rgTrace(&traceInfo, s_offroadArrows);
    int result = zfoffroad(1);
    setRouteReady(0);
    if (distance < 0)
        readTargetDirection(&currentPoint, &heading, &distance);
    offroadDistance = distance;
    currentDistance = 0;
    return result;
}

int setLanguage(const char *language)
{
    if (!language) {
        rgTrace(&traceDebug, s_noLanguageId);
        return 0;
    }
    if (!isLanguageAllowed(language)) {
        rgTrace(&traceSpeech, s_badLanguageId, language);
        return 0;
    }
    SLanguageDriver *driver = findDriver(language);
    if (!driver) {
        rgTrace(&traceSpeech, s_noDriver, language);
        return 0;
    }
    rgTrace(&traceDebug, s_driverChange, activeLanguage ? (const char *)activeLanguage : s_noOldDriver, driver);
    activeLanguage = driver;
    notifyLanguage(languageListener(), activeLanguage);
    return 1;
}
