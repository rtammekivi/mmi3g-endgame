/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBthsHmiCtrlClass.h"

extern const char emptyLanguage[] __asm__("d_0965ef10");

extern const CHBTraceInfo traceActivate __asm__("d_09cfcf8c");
extern const char msgActivate[] __asm__("s_0965ef30");

void CBthsPersistence::start()
{
    CHBTrace trace(&traceActivate);
    trace.info(msgActivate);
    m_persistence.notify(0x80000003, 1);
    m_language = CHBString(emptyLanguage);
    m_statesRequested = 0;
    m_telephony.notify(0xc0000001, 1);
}

extern const CHBTraceInfo traceDeactivate __asm__("d_09cfcf80");
extern const char msgDeactivate[] __asm__("s_0965ef60");

void CBthsPersistence::stop()
{
    CHBTrace trace(&traceDeactivate);
    trace.info(msgDeactivate);
    m_language = CHBString(emptyLanguage);
    m_statesRequested = 0;
    m_telephony.notify(0xc0000001, 0);
}

extern const CHBTraceInfo traceGetStates __asm__("d_09cfcf50");
extern const char msgGetStates[] __asm__("s_0965efc0");
extern const char msgResendLanguage[] __asm__("s_0965eff0");

void CBthsPersistence::updateState()
{
    CHBTrace trace(&traceGetStates);
    trace.info(msgGetStates);
    if (m_language.length()) {
        trace.info(msgResendLanguage);
        if (m_ctrl->m_access.api())
            m_ctrl->m_access.api()->eventLanguage(m_language);
    }
    m_statesRequested = 1;
    requestLanguage();
}

extern const CHBTraceInfo traceResponseReadBuffer __asm__("d_09cfcf68");
extern const char msgResponseReadBuffer[] __asm__("s_0965f078");
extern const char msgLanguageRead[] __asm__("s_0965f0a0");
extern const char defaultLanguage[] __asm__("s_0965f0bc");
extern const char msgLanguage[] __asm__("s_0965f0c4");
extern const char msgLanguageSet[] __asm__("s_0965f0d4");
extern const char msgWrongKey[] __asm__("s_0965f0ec");
extern const char msgReadError[] __asm__("s_0965f0fc");
extern const char msgWrongNamespace[] __asm__("s_0965f108");

void CBthsPersistence::responseReadBuffer(unsigned nameSpace, unsigned long long key, const CByteList &buffer,
                                          const int &error)
{
    CHBTrace trace(&traceResponseReadBuffer);
    trace.info(msgResponseReadBuffer);
    CHBString language;
    unsigned size = buffer.count();
    if (nameSpace == 0) {
        if (error == 0) {
            if (key == 0x20639) {
                char text[256];
                trace.info(msgLanguageRead);
                if (buffer.count() == 0 || buffer[0] == 0) {
                    language = CHBString(defaultLanguage);
                } else {
                    unsigned i;
                    for (i = 0; i < size; i++)
                        text[i] = buffer[i];
                    text[i] = 0;
                    language = text;
                }
                if (trace.isEnabled(64))
                    trace.debug(msgLanguage, language.c_str());
                if (m_language.length() == 0) {
                    m_language = language;
                    if (m_ctrl->m_access.api())
                        m_ctrl->m_access.api()->eventLanguage(language);
                } else {
                    trace.info(msgLanguageSet);
                }
            } else {
                trace.info(msgWrongKey, (int)key);
            }
        } else {
            trace.info(msgReadError, error);
        }
    } else {
        trace.info(msgWrongNamespace, nameSpace);
    }
}
