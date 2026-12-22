/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CGNavDevValuesC1Ev=0x08106ef0 _ZN14CGNavDevValuesD1Ev=0x08100ca8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestETCCountryAbbreviationCalledCountryHandle[] __asm__("s_09843d18");
extern const char s_format[] __asm__("s_09843514");
extern const char s_requestETCCountrySetAbbreviationCalledCountryHandle[] __asm__("s_09843cd4");
extern const char s_requestETCSetDemoModeCalledBUseSO[] __asm__("s_09843c80");
extern const char s_warningIgnoredETCSetDemoMode[] __asm__("s_09843cb0");
extern const char s_requestETCSetMetricSystemCalledMs[] __asm__("s_09843c28");
extern const char s_warningIgnoredETCSetMetricSystem[] __asm__("s_09843c58");
extern const char s_eTCGetCriteriaTranslationCalledAlphasort[] __asm__("s_09844038");
extern const char s_eTCSetACLineCommandCalled[] __asm__("s_09843c04");
extern const char s_eTCTriggerCommandCalled[] __asm__("s_09843bdc");
extern const char s_requestLANGLoadLanguageCalledLanguageSpeakertypeId[] __asm__("s_09843b34");
extern const char s_warningIgnoredLANGLoadLanguage[] __asm__("s_09843b78");
extern const CHBTraceInfo traceInterfaceSGNavETCIn __asm__("d_09d0f6b0");
extern const CHBTraceInfo traceInterfaceSGNavLANGIn __asm__("d_09d0f698");

void CGNavDevCtrl::requestETC_CountryAbbreviation(const CHBString &country)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    int requestHandle = detachRequest();
    if (trace.isEnabled(64))
        trace.debug(s_requestETCCountryAbbreviationCalledCountryHandle, country.c_str(), requestHandle);
    if (isReady() && m_control)
        m_control->getCountryAbbreviation(country, requestHandle);
    else
        responseETC_CountryAbbreviationResult(1, s_format, requestHandle);
}

void CGNavDevCtrl::requestETC_CountrySetAbbreviation(const CHBString &country)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    int requestHandle = detachRequest();
    if (trace.isEnabled(64))
        trace.debug(s_requestETCCountrySetAbbreviationCalledCountryHandle, country.c_str(), requestHandle);
    if (isReady() && m_control)
        m_control->getCountrySetAbbreviation(country, requestHandle);
    else
        responseETC_CountrySetAbbreviationResult(1, s_format, requestHandle);
}

void CGNavDevCtrl::requestETC_SetDemoMode(const int &isOn, const int &useSpeechOutput)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestETCSetDemoModeCalledBUseSO, isOn, useSpeechOutput);
    if (isReady() && m_control)
        m_control->setDemoMode(isOn, useSpeechOutput);
    else
        trace.warning(s_warningIgnoredETCSetDemoMode);
}

void CGNavDevCtrl::requestETC_SetMetricSystem(const int &metricSystem)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestETCSetMetricSystemCalledMs, navMetricSystemName(metricSystem), metricSystem);
    if (isReady() && m_control)
        m_control->setMetricSystem(metricSystem);
    else
        trace.warning(s_warningIgnoredETCSetMetricSystem);
}

void CGNavDevCtrl::requestETC_getCriteriaTranslation(const CGNavDevIntList &criteria, const int &isSorted)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    if (trace.isEnabled(64))
        trace.debug(s_eTCGetCriteriaTranslationCalledAlphasort, isSorted);
    if (isReady() && m_control)
        m_control->translateCriteria(criteria, isSorted);
    else
        responseETC_getCriteriaTranslation(1, CGNavDevValues(), 0);
}

void CGNavDevCtrl::requestETC_SetACLineCommand(const CHBString &command)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    if (trace.isEnabled(64))
        trace.debug(s_eTCSetACLineCommandCalled, command.c_str());
    if (isReady() && m_control)
        m_control->setACLineCommand(command);
    else
        responseETC_SetACLineCommandResult(CHBString());
}

void CGNavDevCtrl::requestETC_TriggerCommand(const unsigned short &command, const unsigned short &parameter, const CHBString &text)
{
    CHBTrace trace(&traceInterfaceSGNavETCIn);
    if (trace.isEnabled(64))
        trace.debug(s_eTCTriggerCommandCalled, command, parameter, text.c_str());
    if (isReady() && m_control)
        m_control->triggerCommand(command, parameter, text);
    else
        responseETC_TriggerCommandResult(0);
}

void CGNavDevCtrl::requestLANG_LoadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId)
{
    CHBTrace trace(&traceInterfaceSGNavLANGIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLANGLoadLanguageCalledLanguageSpeakertypeId, language, speakerType, speakerId);
    if (isReady() && m_language)
        m_language->loadLanguage(language, speakerType, speakerId);
    else
        trace.warning(s_warningIgnoredLANGLoadLanguage);
}
