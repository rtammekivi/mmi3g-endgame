/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN30CNavExLogdevSpeechOutputClientC1Ev=0x08e2af24 _ZTV24CNavExLogdevSpeechOutput=0x098667fc _ZN24CNavExLogdevSpeechOutputC1Ei=0x08e2af74 */
#include "CNavExLogdevSpeechOutput.h"

extern const CHBTraceInfo setLanguageTrace __asm__("d_09d10cbc");
extern const char setLanguageErrorMessage[] __asm__("s_09866840");
extern const CHBTraceInfo requestAvailableSpeakersTrace __asm__("d_09d10cb0");
extern const char requestAvailableSpeakersErrorMessage[] __asm__("s_09866874");
extern const CHBTraceInfo responseLanguageTrace __asm__("d_09d10c98");
extern const CHBTraceInfo responseAvailableSpeakersTrace __asm__("d_09d10c8c");
extern const char responseAvailableSpeakersErrorMessage[] __asm__("s_098668fc");

CNavExLogdevSpeechOutput::CNavExLogdevSpeechOutput(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
}

void CNavExLogdevSpeechOutput::setSpeech_Language(const CNavLanguage &language)
{
    CHBTrace trace(&setLanguageTrace);
    unsigned char languageCode;
    unsigned char region;
    unsigned short variant;
    CNavExSpeechLanguageLogdevFunction &function = m_device->speechLanguage();
    language.split(languageCode, region, variant);
    if (function.setLanguage(languageCode) && function.setLanguage(languageCode) && function.setRegion(region) && function.setVariant(variant)) {
        function.prepare();
        function.sendRequest();
    } else {
        trace.info(setLanguageErrorMessage);
    }
}

void CNavExLogdevSpeechOutput::requestSpeech_AvailableSpeakers(unsigned char language, unsigned char region, unsigned short variant)
{
    CHBTrace trace(&requestAvailableSpeakersTrace);
    CNavExSpeechSpeakersLogdevFunction &function = m_device->speechSpeakers();
    if (function.setLanguage(language) && function.setRegion(region) && function.setVariant(variant)) {
        function.prepare();
        function.sendRequest();
    } else {
        trace.info(requestAvailableSpeakersErrorMessage);
    }
}

int CNavExLogdevSpeechOutput::responseSpeech_Language(CNavLanguage &language, unsigned char &state)
{
    CHBTrace trace(&responseLanguageTrace);
    state = 0;
    CNavExSpeechLanguageLogdevFunction &function = m_device->speechLanguage();
    language.set(function.language().value(), function.region().value(), function.variant().shortValue());
    state = function.state().value();
    return 1;
}

int CNavExLogdevSpeechOutput::responseSpeech_AvailableSpeakers(CNavLanguage &language, CNavSpeakers &speakers)
{
    int ok = 0;
    CHBTrace trace(&responseAvailableSpeakersTrace);
    CNavExSpeechSpeakersLogdevFunction &function = m_device->speechSpeakers();
    language.set(function.language().value(), function.region().value(), function.variant().shortValue());
    {
        CMostPayload payload = function.speakers().payload();
        ok = speakers.parse(payload);
    }
    if (!ok)
        trace.info(responseAvailableSpeakersErrorMessage);
    return ok;
}
