/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN10CSecDriverC1Ev=0x082f2b04 _ZN12CSecJobQueueC1EP7CSecJobj=0x082f2ab4 _ZN12CSpeechQueueC1EP19CSpeechAnnouncementj=0x082f2adc _ZN14CSecBufferTextC1EPcj=0x082f66a4 _ZN19CAnnouncementSourceC2Ev=0x082f9248 _ZN8CSecTextC1Ev=0x08e7cad4 _ZN9CSecTimerC1Ev=0x082f2954 _ZTV10CSecDriver=0x0947d7b0 strchr=0x0804ce00 strlen=0x0804cc08 */
#include "CSecDriver.h"
#include "CSpeechQueue.h"

extern const char registerLanguageText[] __asm__("s_0947cac0");
extern const char registerSpeechText[] __asm__("s_0947cadc");
extern const char registerStateText[] __asm__("s_0947cb50");
extern const char addressText[] __asm__("s_0947cb60");
extern const char deviceNameText[] __asm__("s_0947cb70");
extern const char requestText[] __asm__("s_0947cb80");
extern const char audioMatrixText[] __asm__("s_0947cb8c");
extern const char commandEndText[] __asm__("s_0947cba8");
extern const char answerStartText[] __asm__("s_0947cbac");
extern const char abortAllText[] __asm__("s_0947cbb4");
extern const char speakText[] __asm__("s_0947cbc4");
extern const char speakStateText[] __asm__("s_0947cbf4");
extern const char phonemeStartText[] __asm__("s_0947cc20");
extern const char phonemeModeText[] __asm__("s_0947cc4c");
extern const char phonemeEndText[] __asm__("s_0947cc68");
extern const char setLanguageText[] __asm__("s_0947cc74");
extern const char abortText[] __asm__("s_0947ccbc");
extern const char setAliveText[] __asm__("s_0947cd08");
extern const char waitText[] __asm__("s_0947cd58");
extern const char eventText[] __asm__("s_0947cd80");
extern const char getLanguageText[] __asm__("s_0947cd8c");
extern const char classFormatText[] __asm__("s_0947cdc8");
extern const char classTextFormatText[] __asm__("s_0947cdd8");
extern const char messageFormat[] __asm__("s_0947ced4");
extern const char forceLanguage[] __asm__("s_0947d0d0");
extern const char timeStamp3[] __asm__("s_0947d7d4");
extern const char emptyText[] __asm__("s_0947d7e0");
extern const char escapedAlert[] __asm__("s_0947d820");
extern const char escapedBackspace[] __asm__("s_0947d824");
extern const char escapedTab[] __asm__("s_0947d828");
extern const char escapedNewline[] __asm__("s_0947d82c");
extern const char escapedVertical[] __asm__("s_0947d830");
extern const char escapedFeed[] __asm__("s_0947d834");
extern const char escapedReturn[] __asm__("s_0947d838");
extern const char escapedBackslash[] __asm__("s_0947d83c");
extern const char escapedQuote[] __asm__("s_0947d840");
extern const char plainAnnounced[] __asm__("s_0947d844");
extern const char languageSettings[] __asm__("s_094854b0");
extern const char spanish[] __asm__("s_094854d4");
extern const char dutch[] __asm__("s_094854d8");

inline void *operator new(unsigned, void *place) { return place; }

struct SSecConfiguration {
    char m_0[16];
    bool m_speakTurnInto;
    bool m_speakDestination;
    bool m_18;
    bool m_noUnknownNames;
    bool m_cancelPredecessor;
    bool m_noDynamicContent;
    bool m_forceLanguage;
    char m_23[217];
    int m_languageTime;
    int m_244[18];
    const char *m_phonemePath;
};

struct SPhonemeSettings {
    int m_0[14];
    int m_waitTime;
};

struct CSecLanguageCode {
    union {
        char m_code[2];
        short m_value;
    };
    short m_dialect;
};

class CSecBufferText {
public:
    CSecBufferText(char *buffer, unsigned size);
    virtual const char *text() const;
    virtual int append(const char *text);
    virtual int append(char character);

private:
    unsigned m_size;
    char *m_buffer;
};

unsigned textLength(const char *text) __asm__("strlen");
void clearSecText(CSecText *text) __asm__("FUN_0822c3a8");
extern const char *(*const bufferTextContent)(const CSecBufferText *text) __asm__("d_0986f630");
extern char plainText[384] __asm__("d_09cd858c");
extern CSecJob jobStorage[6] __asm__("d_09cd7ac4");
extern CSpeechAnnouncement announcementStorage[4] __asm__("d_09cd7850");
extern const SSecConfiguration secConfiguration __asm__("d_0987496c");
extern SPhonemeSettings phonemeSettings __asm__("d_09874a28");
extern void *grammar __asm__("d_09a334c8");
extern const char *settingPaths[] __asm__("d_09874a68");

void readGrammarLanguages(void *grammar, const char *path, char *settings, unsigned size) __asm__("FUN_08e5ac40");

inline CSecSettings::CSecSettings()
{
    m_isLanguageChanged = 0;
    m_isChangingLanguage = 0;
    m_328 = 0;
    m_332 = 0;
    m_option336 = secConfiguration.m_speakTurnInto != 0;
    m_option340 = secConfiguration.m_noUnknownNames != 0;
    m_option344 = secConfiguration.m_cancelPredecessor != 0;
    m_348 = secConfiguration.m_languageTime;
    m_option352 = secConfiguration.m_noDynamicContent != 0;
    m_option356 = secConfiguration.m_speakDestination != 0;
    m_360 = secConfiguration.m_forceLanguage != 0;
    m_optionCount = 0;
    m_368 = textLength(secConfiguration.m_phonemePath) != 0;
    m_isTablePending = 1;
}

CSecDriver::CSecDriver()
    : m_isOpen(0), m_isInitialized(0), m_handle(0), m_sequence(0), m_isTraced(0), m_isSpeaking(0), m_hasMessage(0)
{
    m_settings.m_registerSpeech = registerSpeechText;
    m_settings.m_registerLanguage = registerLanguageText;
    m_settings.m_registerState = registerStateText;
    m_settings.m_address = addressText;
    m_settings.m_deviceName = deviceNameText;
    m_settings.m_request = requestText;
    m_settings.m_audioMatrix = audioMatrixText;
    m_settings.m_commandEnd = commandEndText;
    m_settings.m_answerStart = answerStartText;
    m_settings.m_abortAll = abortAllText;
    m_settings.m_speak = speakText;
    m_settings.m_speakState = speakStateText;
    m_settings.m_phonemeStart = phonemeStartText;
    m_settings.m_phonemeMode = phonemeModeText;
    m_settings.m_phonemeEnd = phonemeEndText;
    m_settings.m_setLanguage = setLanguageText;
    m_settings.m_abort = abortText;
    m_settings.m_setAlive = setAliveText;
    m_settings.m_wait = waitText;
    m_settings.m_event = eventText;
    m_settings.m_getLanguage = getLanguageText;
    m_settings.m_classFormat = classFormatText;
    m_settings.m_classTextFormat = classTextFormatText;
    new (&secJobs) CSecJobQueue(jobStorage, sizeof(jobStorage));
    new (&speechQueue) CSpeechQueue(announcementStorage, sizeof(announcementStorage));
    m_openTimer.start();
    secJobLock.initialize();
    speechLock.initialize();
}

void CSecDriver::run()
{
    for (;;) {
        powerUp();
        checkJobs();
        checkAnnouncements();
        waitForWork();
        if (m_hasMessage) {
            CSecText *message = &m_message;
            secInfo.print(messageFormat, message->text());
            clearSecText(message);
            _smp_xchg(&m_hasMessage, 0);
        }
        if (m_settings.m_isLanguageChanged)
            checkLanguageRequest();
        if (!secLanguage.isSet() && m_settings.m_languageTimer.isExpired(m_settings.m_348)) {
            m_settings.m_languageTimer.start();
            retrieveCurrentLanguage();
            setNavigationLanguage();
        }
        if (secLanguage.isSet() && !secLanguage.isRequested() && m_settings.m_languageTimer.isExpired(m_settings.m_348)) {
            if (!m_isLanguageRequested)
                m_settings.m_languageTimer.start();
            if (m_settings.m_360) {
                const char *name = secLanguage.name();
                secInfo.print(forceLanguage, name);
                secLanguage.request(name);
                setLanguage(name);
            } else if (m_isOpen) {
                requestLanguage();
            } else {
                open(1);
            }
        }
        if (secLanguage.isRequested() && !secLanguage.isConsistent()) {
            secLanguage.setName(secLanguage.requestedName());
            setNavigationLanguage();
        }
        if (m_settings.m_368 && m_settings.m_isTablePending && secLanguage.isSet() && m_openTimer.isExpired(phonemeSettings.m_waitTime)) {
            loadPhonemeTable();
            m_openTimer.start();
        }
    }
}

void CSecDriver::announceText(const char *text, int priority)
{
    CSecBufferText content(plainText, sizeof(plainText));
    secInfo.print(timeStamp3, hbMilliseconds());
    if (!text || !textLength(text)) {
        secWarning.print(emptyText);
        return;
    }
    const char *character = text;
    CSecBufferText *out = &content;
    for (; *character; character++) {
        switch (*character) {
        case '\a':
            out->append(escapedAlert);
            break;
        case '\b':
            out->append(escapedBackspace);
            break;
        case '\t':
            out->append(escapedTab);
            break;
        case '\n':
            out->append(escapedNewline);
            break;
        case '\v':
            out->append(escapedVertical);
            break;
        case '\f':
            out->append(escapedFeed);
            break;
        case '\r':
            out->append(escapedReturn);
            break;
        case '\\': {
            const char *next = character + 1;
            if (*next == '\\') {
                out->append(escapedBackslash);
                character = next;
            } else if (*next == '\'') {
                out->append(escapedQuote);
                character = next;
            } else {
                out->append(escapedBackslash);
            }
            break;
        }
        case '\'':
            out->append(escapedQuote);
            break;
        default:
            out->append(*character);
            break;
        }
    }
    speakWords(bufferTextContent(&content), priority);
    secInfo.print(plainAnnounced, text);
}

int CSecDriver::retrieveLanguages(CSecLanguageCode *languages, int size)
{
    char settings[512];
    int count = 0;
    readGrammarLanguages(grammar, settingPaths[15], settings, sizeof(settings));
    secInfo.print(languageSettings, settings);
    int isInvalid = !languages | (size <= 0);
    if (isInvalid)
        return -1;
    if (settings[0] == '#')
        return -1;
    if (!textLength(settings))
        return 0;
    const char *code = settings;
    const char *separator;
    while ((separator = strchr(code, ',')) && count < size - 1) {
        languages[count].m_code[0] = code[0];
        languages[count].m_code[1] = code[1];
        int hasDialect = (code[2] != 0) & (code[2] != ',');
        if (hasDialect)
            languages[count].m_dialect = dialect(code + 3);
        else
            languages[count].m_dialect = 0;
        if (languages[count].m_value == 0x7365)
            languages[count].m_dialect = dialect(spanish);
        if (languages[count].m_value == 0x6c6e)
            languages[count].m_dialect = dialect(dutch);
        count++;
        code = separator + 1;
    }
    code += *code == ',';
    if (*code) {
        languages[count].m_code[0] = code[0];
        languages[count].m_code[1] = code[1];
        int hasDialect = (code[2] != 0) & (code[2] != ',');
        if (hasDialect)
            languages[count].m_dialect = dialect(code + 3);
        else
            languages[count].m_dialect = 0;
        count++;
    }
    return count;
}
