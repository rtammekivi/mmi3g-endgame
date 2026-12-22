/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: pthread_self=0x0804c3f0 strchr=0x0804ce00 strlen=0x0804cc08 strstr=0x0804ae2c */
#include "CSecDriver.h"

extern const char answerError[] __asm__("s_094847e0");
extern const char closeText[] __asm__("s_0948481c");
extern const char prompterOk[] __asm__("s_09484820");
extern const char prompterError[] __asm__("s_09484844");
extern const char prompterAborted[] __asm__("s_0948486c");
extern const char abortOk[] __asm__("s_09484898");
extern const char speakingDone[] __asm__("s_094848c0");
extern const char languageChanged[] __asm__("s_094848e8");
extern const char languageAnswer[] __asm__("s_09484908");
extern const char stateText[] __asm__("s_09484924");
extern const char openText[] __asm__("s_09484940");
extern const char illegalLanguage[] __asm__("s_09484944");
extern const char unknownState[] __asm__("s_09484978");
extern const char openQuote[] __asm__("s_0948498c");
extern const char closeQuote[] __asm__("s_09484990");
extern const char enterThread[] __asm__("s_09484994");

void lockReader() __asm__("FUN_08e886d8");
void unlockReader() __asm__("FUN_08e88704");
int secRead(int handle, char *buffer, unsigned capacity, int *size) __asm__("FUN_0804b190");

static inline int isLetter(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void CSecDriver::readState()
{
    char buffer[512];
    char language[8];
    int size = 0;
    int startLength = strlen(m_settings.m_answerStart);
    if (!m_handle)
        return;
    lockReader();
    int result = secRead(m_handle, buffer, sizeof(buffer) - 1, &size);
    unlockReader();
    if (!result)
        return;
    if (!buffer[0] || size <= startLength) {
        if (!m_hasMessage) {
            m_message.print(answerError);
            m_message.print((unsigned long)size);
            m_message.print(closeText);
            _smp_xchg(&m_hasMessage, 1);
        }
    } else if (strstr(buffer, prompterOk) || strstr(buffer, prompterError) ||
               strstr(buffer, prompterAborted) || strstr(buffer, abortOk)) {
        _smp_xchg(&m_isSpeaking, 0);
        if (!m_hasMessage) {
            m_message.print(speakingDone);
            _smp_xchg(&m_hasMessage, 1);
        }
    } else if (strstr(buffer, languageChanged) || strstr(buffer, languageAnswer)) {
        int length = 0;
        const char *text = strchr(buffer, 39);
        if (text) {
            text++;
            do {
                if (!text)
                    break;
                if (!isLetter(*text) && *text != '_')
                    break;
                language[length] = *text;
                length++;
                text++;
            } while (length <= 6);
            _smp_xchg(&m_isLanguageRequested, 0);
            language[length] = 0;
            if (secLanguage.isValid(language)) {
                secLanguage.request(language);
                if (!m_hasMessage) {
                    m_message.print(stateText);
                    m_message.print(secLanguage.requestedName());
                    m_message.print(openText);
                    m_message.print(buffer);
                    m_message.print(closeText);
                    _smp_xchg(&m_hasMessage, 1);
                }
                _smp_xchg(&m_settings.m_isLanguageChanged, 1);
            } else {
                secLanguage.clearRequest();
                m_message.print(illegalLanguage);
                m_message.print(openText);
                m_message.print(buffer);
                m_message.print(closeText);
                _smp_xchg(&m_hasMessage, 1);
            }
        }
    } else if (!m_hasMessage) {
        m_message.print(unknownState);
        m_message.print((unsigned long)size);
        m_message.print(openQuote);
        m_message.print(buffer);
        m_message.print(closeQuote);
        _smp_xchg(&m_hasMessage, 1);
    }
}

void CSecDriver::readerThread()
{
    m_message.print(enterThread);
    m_message.print(pthread_self());
    _smp_xchg(&m_hasMessage, 1);
    for (;;) {
        readState();
        hbSleep(2);
    }
}
