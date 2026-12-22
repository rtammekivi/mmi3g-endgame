/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CSpeechAnnouncementC1Ev=0x082f1968 _ZN7CSecJobC1Ev=0x082f1ec0 getcwd=0x0804bdec pthread_self=0x0804c3f0 strlen=0x0804cc08 */
#include "CSecDriver.h"
#include "CSpeechQueue.h"

extern const char audioAcknowledged[] __asm__("s_0947c680");
extern const char noWords[] __asm__("s_0947c754");
extern const char notInitialized[] __asm__("s_0947c774");
extern const char pendingJobs[] __asm__("s_0947c79c");
extern const char wordsTooLong[] __asm__("s_0947c7b0");
extern const char queueFull[] __asm__("s_0947c7e8");
extern const char initializeSec[] __asm__("s_0947cef8");
extern const char versionText[] __asm__("s_0947cf08");
extern const char threadText[] __asm__("s_0947cf18");
extern const char directoryText[] __asm__("s_0947cf28");
extern const char speakTurnInto[] __asm__("s_0947cf48");
extern const char noUnknownNames[] __asm__("s_0947cf6c");
extern const char cancelPredecessor[] __asm__("s_0947cf90");
extern const char languageCallTime[] __asm__("s_0947cfb4");
extern const char noDynamicContent[] __asm__("s_0947cfdc");
extern const char speakDestination[] __asm__("s_0947d000");
extern const char forceLanguage[] __asm__("s_0947d024");
extern const char addOnPhonemes[] __asm__("s_0947d048");
extern const char phonemeWaitTime[] __asm__("s_0947d06c");
extern const char phonemePath[] __asm__("s_0947d094");
extern const char waitingForPower[] __asm__("s_0947d0b8");
extern const char invalidManeuver[] __asm__("s_0947d244");
extern const char pendingManeuvers[] __asm__("s_0947d278");
extern const char inputQueueFull[] __asm__("s_0947d2a8");
extern const char languageInconsistent[] __asm__("s_0947d2e8");
extern const char maneuverQueued[] __asm__("s_0947d338");
extern const char changeLanguage[] __asm__("s_094856dc");

struct SPhonemeSettings {
    int m_0[14];
    int m_waitTime;
};

struct SSecConfiguration {
    char m_0[316];
    const char *m_phonemePath;
};

extern "C" char *getcwd(char *buffer, unsigned size);

extern SSecConfiguration secConfiguration __asm__("d_0987496c");
extern SPhonemeSettings phonemeSettings __asm__("d_09874a28");
extern int audioState __asm__("d_09a32fc4");

void configureTraces() __asm__("FUN_082f2d24");
const char *secVersion() __asm__("FUN_082f68f4");
const char *secBuildDate() __asm__("FUN_082f6908");
void connectLanguageStorage(CSecDriver *driver) __asm__("FUN_082f2fec");
void disconnectLanguageStorage(CSecDriver *driver) __asm__("FUN_082f318c");
int isPowerDown(int component) __asm__("FUN_082f2928");
void resetGrammar(int size) __asm__("FUN_08ec969c");
void readLanguageCode(const char *code) __asm__("FUN_082abb38");

void CSecDriver::acknowledgeAudio(int state)
{
    secJobLock.lock();
    audioState = state;
    secJobLock.unlock();
    if (m_isTraced)
        secInfo.print(audioAcknowledged, state);
}

int CSecDriver::speakWords(const char *words, int priority)
{
    CSecJob job;
    if (!words) {
        secError.print(noWords);
        return 0;
    }
    if (!m_isInitialized) {
        secError.print(notInitialized);
        return 0;
    }
    if (!secJobs.isEmpty() && m_settings.m_option344) {
        secInfo.print(pendingJobs, secJobs.count());
        cancelSpeech(1);
    }
    int length = strlen(words);
    if (length + 1 > CSecJob::TEXT_SIZE) {
        secError.print(wordsTooLong, length, CSecJob::TEXT_SIZE);
        return 0;
    }
    if (secJobs.isFull()) {
        secError.print(queueFull, words);
        return 0;
    }
    job.setState(1);
    job.setText(words, length);
    job.setPriority(priority);
    secJobLock.lock();
    secJobs.add(job);
    secJobLock.unlock();
    return 1;
}

void CSecDriver::announce(const CSpeechAnnouncement &announcement)
{
    CSpeechAnnouncement content;
    if (content.hasContent()) {
        secWarning.print(invalidManeuver, announcement.maneuver(0));
        return;
    }
    if (m_isTraced)
        secInfo.print(pendingManeuvers, speechQueue.count());
    if (speechQueue.isFull()) {
        secError.print(inputQueueFull, announcement.maneuver(0));
        return;
    }
    if (!secLanguage.isConsistent()) {
        const char *name = secLanguage.name();
        secError.print(languageInconsistent, name, secLanguage.requestedName());
        return;
    }
    speechLock.lock();
    speechQueue.add(announcement);
    speechLock.unlock();
    secInfo.print(maneuverQueued, hbMilliseconds());
}

void CSecDriver::initialize()
{
    char directory[64];
    configureTraces();
    secInfo.print(initializeSec);
    const char *version = secVersion();
    secInfo.print(versionText, version, secBuildDate());
    secInfo.print(threadText, pthread_self());
    secInfo.print(directoryText, getcwd(directory, sizeof(directory)));
    connectLanguageStorage(this);
    connectGrammar();
    initializeOptions();
    secInfo.print(speakTurnInto, m_settings.m_option336);
    secInfo.print(noUnknownNames, m_settings.m_option340);
    secInfo.print(cancelPredecessor, m_settings.m_option344);
    secInfo.print(languageCallTime, m_settings.m_348);
    secInfo.print(noDynamicContent, m_settings.m_option352);
    secInfo.print(speakDestination, m_settings.m_option356);
    secInfo.print(forceLanguage, m_settings.m_360);
    secInfo.print(addOnPhonemes, m_settings.m_368);
    secInfo.print(phonemeWaitTime, phonemeSettings.m_waitTime);
    secInfo.print(phonemePath, secConfiguration.m_phonemePath);
    m_settings.m_languageTimer.start();
    open(1);
}

void CSecDriver::powerUp()
{
    if (isPowerDown(4)) {
        startPhonemeLoader();
        saveCurrentLanguage();
        waitForLanguage();
        disconnectLanguageStorage(this);
        resetGrammar(512);
        short count = 0;
        do {
            if (count % 10 == 0)
                secInfo.print(waitingForPower);
            count++;
            hbSleep(100);
        } while (isPowerDown(4));
    }
}

void CSecDriver::changeModuleLanguage(const char *command)
{
    if (!command)
        return;
    secInfo.print(changeLanguage, command);
    char kind = *command;
    const char *language = command + 2;
    while (*language == ' ')
        language++;
    switch (kind) {
    case '0':
        checkLanguageRequest();
        break;
    case '1':
        secLanguage.setName(language);
        break;
    case '2':
        setNavigationLanguage();
        break;
    case '3':
        setLanguage(language);
        break;
    case '4':
        saveCurrentLanguage();
        break;
    case '5':
        requestLanguage();
        break;
    case '6':
        readLanguageCode(language);
        break;
    }
}

int CSecTimer::isExpired(int duration) const
{
    if (duration <= 10)
        return hbMilliseconds() > m_start;
    return hbMilliseconds() > m_start + duration / 10;
}
