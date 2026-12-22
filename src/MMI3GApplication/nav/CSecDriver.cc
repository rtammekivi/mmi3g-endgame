/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 */
#include "CSecDriver.h"

extern const char registerFailed[] __asm__("s_094842f0");
extern const char emptyCall[] __asm__("s_0948431c");
extern const char invalidHandle[] __asm__("s_09484350");
extern const char callFailed[] __asm__("s_09484378");
extern const char callSent[] __asm__("s_094843b8");
extern const char stillRequested[] __asm__("s_094843d0");
extern const char shortCommand[] __asm__("s_09484408");
extern const char retrieveLanguage[] __asm__("s_09484414");
extern const char cannotOpen[] __asm__("s_0948443c");
extern const char openFailed[] __asm__("s_0948445c");
extern const char opened[] __asm__("s_0948447c");
extern const char clientFailed[] __asm__("s_094844a4");
extern const char speakText[] __asm__("s_094844dc");
extern const char longCommand[] __asm__("s_094844f8");
extern const char speakTime[] __asm__("s_09484508");
extern const char setLanguageText[] __asm__("s_09484784");
extern const char abortText[] __asm__("s_0948479c");

int secOpen(const char *name, int mode) __asm__("FUN_0804a09c");

int CSecDriver::registerClient()
{
    if (m_isOpen && m_handle) {
        if (!writeCommand(m_settings.m_registerSpeech)) {
            secError.print(registerFailed);
            return 0;
        }
        if (!writeCommand(m_settings.m_registerLanguage)) {
            secError.print(registerFailed);
            return 0;
        }
        if (!writeCommand(m_settings.m_registerState)) {
            secError.print(registerFailed);
            return 0;
        }
        return 1;
    }
    return 0;
}

int CSecDriver::sendSystemCall(const char *command)
{
    unsigned length;
    if (!command || !(length = strlen(command))) {
        secInfo.print(emptyCall);
        return 1;
    }
    if (!m_handle) {
        secError.print(invalidHandle);
        return 0;
    }
    if (!secWrite(m_handle, command, length)) {
        secError.print(callFailed);
        return 0;
    }
    secInfo.print(callSent, command);
    return 1;
}

void CSecDriver::requestLanguage()
{
    char command[1024];
    if (m_isLanguageRequested) {
        secInfo.print(stillRequested);
        return;
    }
    m_sequence++;
    hbFormat(command, sizeof(command) - 1, shortCommand, m_settings.m_request, m_sequence, m_settings.m_getLanguage);
    secInfo.print(retrieveLanguage);
    _smp_xchg(&m_isLanguageRequested, 1);
    sendSystemCall(command);
}

int CSecDriver::open(int isRetry)
{
    if (m_isOpen)
        return 1;
    m_handle = secOpen(deviceName(), 0);
    if (!m_handle) {
        if (isRetry) {
            secInfo.print(cannotOpen);
            return 0;
        }
        secError.print(openFailed);
        return 0;
    }
    m_isOpen = 1;
    secInfo.print(opened);
    if (!registerClient()) {
        close();
        secError.print(clientFailed);
        return 0;
    }
    requestLanguage();
    return 1;
}

int CSecDriver::abortAll()
{
    char command[1024];
    if (m_isOpen && m_handle) {
        m_sequence++;
        hbFormat(command, sizeof(command) - 1, shortCommand, m_settings.m_request, m_sequence, m_settings.m_abortAll);
        return sendSystemCall(command);
    }
    return 0;
}

int CSecDriver::speakImmediately(const char *words)
{
    char command[1024];
    if (!m_isOpen && !open(1))
        return 0;
    secInfo.print(speakText, words);
    hbFormat(command, sizeof(command) - 1, longCommand, m_settings.m_request, ++m_sequence, m_settings.m_speak, words, m_settings.m_commandEnd);
    secInfo.print(speakTime, hbMilliseconds());
    sendSystemCall(command);
    hbFormat(command, sizeof(command) - 1, shortCommand, m_settings.m_request, ++m_sequence, m_settings.m_wait);
    sendSystemCall(command);
    return 1;
}

int CSecDriver::setLanguage(const char *language)
{
    char command[1024];
    cancelSpeech(1);
    const char *name = language;
    if (!name) {
        retrieveCurrentLanguage();
        name = secLanguage.name();
    }
    if (!m_isOpen && !open(0))
        return 0;
    secInfo.print(setLanguageText, name);
    m_sequence++;
    hbFormat(command, sizeof(command) - 1, longCommand, m_settings.m_request, m_sequence, m_settings.m_setLanguage, name, m_settings.m_commandEnd);
    sendSystemCall(command);
    return 1;
}

int CSecDriver::abortSpeech()
{
    char command[1024];
    m_sequence++;
    hbFormat(command, sizeof(command) - 1, shortCommand, m_settings.m_request, m_sequence, m_settings.m_abort);
    secInfo.print(abortText);
    return sendSystemCall(command);
}
