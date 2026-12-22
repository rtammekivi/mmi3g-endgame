#ifndef CSECDRIVER_H
#define CSECDRIVER_H

#pragma interface

#include "CPhonemeTable.h"

extern "C" unsigned strlen(const char *text);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int strncmp(const char *a, const char *b, unsigned size);
extern "C" char *strstr(const char *text, const char *pattern);
extern "C" char *strchr(const char *text, int character);
extern "C" int atoi(const char *text);
extern "C" int pthread_self();

int hbFormat(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int hbMilliseconds() __asm__("FUN_08e882c4");
int secWrite(int handle, const char *data, unsigned size) __asm__("FUN_0804ad14");
int hbSleep(int seconds) __asm__("FUN_08e880d8");

static __inline__ unsigned _smp_xchg(volatile unsigned *dst, unsigned src)
{
    unsigned res;
    __asm__ __volatile__(
        "mov.l	@%1,r0;"
        "mov	%1,r4;"
        "0:"
        "mov	%2,r5;"
        "trapa	#0xff;"
        "bf	0b;"
        "mov	r0,%0;"
        : "=&r"(res)
        : "r"(dst), "r"(src)
        : "r0", "r4", "r5", "cc", "memory");
    return res;
}

class CSecText {
public:
    virtual const char *text() const;
    virtual int append(const char *text);
    virtual int append(char character);
    virtual int vf3();
    virtual int vf4();
    virtual int vf5();
    virtual int appendNumber(int value, const char *format);
    virtual int vf7();
    virtual int appendNumber(unsigned long value, const char *format);
    virtual int vf9();
    virtual int vf10();
    virtual int vf11();
    virtual int vf12();
    virtual void clear();
    virtual int vf14();
    virtual void finish();
    CSecText();
    CSecText(const CSecText &text);
    CSecText(const char *text);
    void reset() __asm__("FUN_0822c3a8");
    int set(const char *text) __asm__("FUN_08e7cb70");
    int isEmpty() const __asm__("FUN_082f8b68");
    int print(char character) __asm__("FUN_08e7cbf0");
    int appendBytes(const char *bytes, int count) __asm__("FUN_08e7cdec");
    int print(const char *text) __asm__("FUN_08e7d0c8");
    int print(int value) __asm__("FUN_08e7cc24");
    int print(unsigned long value) __asm__("FUN_08e7cc5c");

private:
    int m_4[65];
};

extern const char *(*secTextContent)(const CSecText *text) __asm__("d_0986f5d4");

class CSecLanguage {
public:
    const char *name() const __asm__("FUN_082f29c0");
    const char *requestedName() const __asm__("FUN_082f29ec");
    int isValid(const char *name) const __asm__("FUN_082f7e44");
    int request(const char *name) __asm__("FUN_082f2a00");
    void clearRequest() __asm__("FUN_082f7e20");
    int isSet() const __asm__("FUN_082f2980");
    int isConsistent() const __asm__("FUN_082f29a8");
    int setName(const char *name) __asm__("FUN_082f29d4");
    int isRequested() const __asm__("FUN_082f2992");
    void invalidate() __asm__("FUN_082f7dfc");
    void prepareChange() __asm__("FUN_082f7ef0");
    void acceptRequest() __asm__("FUN_082f7f0c");
    int setName(int isSpoken, const char *name) __asm__("FUN_082f7e88");

private:
    enum { SET = 1, REQUESTED = 16, CONSISTENT = 0x8000 };

    bool hasName() const { return m_flags & SET; }
    bool hasRequest() const { return m_flags & REQUESTED; }

    unsigned m_flags;
    char m_name[8];
    char m_requestedName[8];
};

extern CSecLanguage secLanguage __asm__("d_09cd1b5c");

struct CSecOption {
    const char *m_name;
    int *m_value;
};

class CSecTimer {
public:
    CSecTimer();
    void start() __asm__("FUN_082f70fc");
    int isExpired(int duration) const __asm__("FUN_082f711c");

private:
    int m_start;
};

struct CSecSettings {
    CSecSettings();

    CSecTimer m_languageTimer;
    unsigned m_isLanguageChanged;
    unsigned m_isChangingLanguage;
    int m_328;
    int m_332;
    int m_option336;
    int m_option340;
    int m_option344;
    int m_348;
    int m_option352;
    int m_option356;
    int m_360;
    int m_optionCount;
    int m_368;
    int m_isTablePending;
    const char *m_registerSpeech;
    const char *m_registerLanguage;
    const char *m_registerState;
    const char *m_address;
    const char *m_deviceName;
    const char *m_request;
    const char *m_audioMatrix;
    const char *m_commandEnd;
    const char *m_answerStart;
    const char *m_abortAll;
    const char *m_speak;
    const char *m_speakState;
    const char *m_phonemeStart;
    const char *m_phonemeMode;
    const char *m_phonemeEnd;
    const char *m_setLanguage;
    const char *m_abort;
    const char *m_setAlive;
    const char *m_wait;
    const char *m_event;
    const char *m_getLanguage;
    const char *m_classFormat;
    const char *m_classTextFormat;
};

class CSpeechAnnouncement;
class CSpeechPhrase;
struct CSecLanguageCode;

class CAnnouncementSource {
public:
    CAnnouncementSource();
    virtual void announce(const CSpeechAnnouncement &announcement);
    virtual void vf1();
    virtual void vf2();
    virtual ~CAnnouncementSource();

protected:
    int m_4[2];
    int m_12;
};

class CSecDriver : public CAnnouncementSource {
public:
    CSecDriver();
    virtual void announce(const CSpeechAnnouncement &announcement) __asm__("FUN_082f4d78");
    int registerClient() __asm__("FUN_08300848");
    int sendSystemCall(const char *command) __asm__("FUN_08300910");
    void requestLanguage() __asm__("FUN_083009a4");
    int open(int isRetry) __asm__("FUN_08300a3c");
    int abortAll() __asm__("FUN_08300af0");
    int speakImmediately(const char *words) __asm__("FUN_08300b58");
    int setLanguage(const char *language) __asm__("FUN_08300c2c");
    void abortSpeech() __asm__("FUN_08300ce8");
    void readState() __asm__("FUN_08300d54");
    void readerThread() __asm__("FUN_08301060");
    void loadPhonemeTable() __asm__("FUN_083011fc");
    int retrievePhoneme(const char *name, CSecText &phoneme) __asm__("FUN_083013f4");
    void initializeOptions() __asm__("FUN_083015f8");
    void parseOption(const char *option) __asm__("FUN_08301658");
    void speakGreeting(const char *command) __asm__("FUN_08301730");
    const char *deviceName() const __asm__("FUN_083007d0");
    int close() __asm__("FUN_083007e4");
    void cancelSpeech(int level) __asm__("FUN_082f21c4");
    int speakWords(const char *words, int priority) __asm__("FUN_082f2464");
    const char *languageName(int id) const __asm__("FUN_08302678");
    void saveCurrentLanguage() __asm__("FUN_08302850");
    int setNavigationLanguage() __asm__("FUN_083028dc");
    void checkLanguageRequest() __asm__("FUN_08302a10");
    static void reportStatus(int unused, int status) __asm__("FUN_08302c28");
    void checkJobs() __asm__("FUN_082f25b4");
    void checkAnnouncements() __asm__("FUN_082f4f04");
    void announceStatus(const CSpeechAnnouncement *announcement) __asm__("FUN_082f3fec");
    void waitForWork() __asm__("FUN_082f2d0c");
    const char *status() __asm__("FUN_082f2da4");
    void run() __asm__("FUN_082f326c");
    int request() const __asm__("FUN_082f2a44");
    int acknowledge() const __asm__("FUN_082f2a5c");
    void announceText(const char *text, int priority) __asm__("FUN_082f66c4");
    int retrieveLanguages(CSecLanguageCode *languages, int size) __asm__("FUN_083026ac");
    short dialect(const char *code) const __asm__("FUN_083025a0");
    void changeModuleLanguage(const char *command) __asm__("FUN_08302ad4");
    void acknowledgeAudio(int state) __asm__("FUN_082f1f28");
    void initialize() __asm__("FUN_082f3034");
    void powerUp() __asm__("FUN_082f31b0");
    void initializeStreetNames() __asm__("FUN_08301f18");
    void connectGrammar() __asm__("FUN_08302d2c");
    void waitForLanguage() __asm__("FUN_08301eec");
    void startPhonemeLoader() __asm__("FUN_083011dc");
    void buildWaypointGuidance(const CSpeechAnnouncement *announcement) __asm__("FUN_082f839c");
    void buildTurnOffPreparation(const CSpeechAnnouncement *announcement) __asm__("FUN_082f85c0");
    void buildTurnOffApproach(const CSpeechAnnouncement *announcement) __asm__("FUN_082f86f0");
    void buildRoundaboutApproach(const CSpeechAnnouncement *announcement) __asm__("FUN_082f8990");
    void buildCombination(CSpeechPhrase *phrase, const CSpeechAnnouncement *announcement) __asm__("FUN_082f9094");
    CSpeechPhrase *followingAddition(const CSpeechAnnouncement *announcement) __asm__("FUN_08302e34");
    CSpeechPhrase *followingCombination(const CSpeechAnnouncement *announcement) __asm__("FUN_08303568");
    int streetName(int street, CSecText &name, char *kind) __asm__("FUN_08303f70");
    int retrieveNamePhoneme(CSecText &phoneme, const char *name, int isCity, int country, char *gender) __asm__("FUN_08302068");
    int streetCountry(int street) const __asm__("FUN_08303f4c");
    int retrieveDestination(int destination, char *city, char *street) __asm__("FUN_082f8ba0");
    void buildRouteCalculation(const CSpeechAnnouncement *announcement) __asm__("FUN_082f8d5c");
    int destinationStreet() const __asm__("FUN_0830422c");
    int parseManeuverAction(const char *command) __asm__("FUN_083017a4");
    void clearJobs() __asm__("FUN_082f2fd0");
    void setTraced(int isTraced) __asm__("FUN_082f6adc");
    void abortCurrentSpeech() __asm__("FUN_082f6aec");
    void reloadPhonemeTable() __asm__("FUN_082f6b00");
    void retrieveCurrentLanguage() __asm__("FUN_083025d8");

private:
    int writeCommand(const char *command) { return secWrite(m_handle, command, strlen(command) + 1); }

    int m_isOpen;
    int m_isInitialized;
    int m_handle;
    unsigned m_sequence;
    int m_isTraced;
    unsigned m_isSpeaking;
    unsigned m_isLanguageRequested;
    CSecText m_message;
    unsigned m_hasMessage;
    CSecTimer m_openTimer;
    CSecSettings m_settings;
};

#endif
