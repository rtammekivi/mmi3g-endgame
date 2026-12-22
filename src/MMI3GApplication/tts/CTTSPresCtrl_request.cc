/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07dd0 __asm__("d_09d07dd0");
extern const CHBTraceInfo d_09d07ddc __asm__("d_09d07ddc");
extern const CHBTraceInfo d_09d07de8 __asm__("d_09d07de8");
extern const CHBTraceInfo d_09d07df4 __asm__("d_09d07df4");
extern const CHBTraceInfo d_09d07e0c __asm__("d_09d07e0c");
extern const char s_0971048c[] __asm__("s_0971048c");
extern const char s_097104b0[] __asm__("s_097104b0");
extern const char s_097104b4[] __asm__("s_097104b4");
extern const char s_097104d0[] __asm__("s_097104d0");
extern const char s_097104f0[] __asm__("s_097104f0");
extern const char s_0971050c[] __asm__("s_0971050c");
extern const char s_09710538[] __asm__("s_09710538");
extern const char s_09711040[] __asm__("s_09711040");

void CTTSPresCtrl::requestSetPitchInt(const unsigned &pitch)
{
    CHBTrace trace(&d_09d07dd0);
    trace.info(s_0971048c, pitch);
    if (!checkTTSReady(UPD_ID_requestSetPitch))
        return;
    if (m_minPitchValidity == TTS_DATA_VALID && m_maxPitchValidity == TTS_DATA_VALID && pitch <= getMaxPitch() && pitch >= getMinPitch()) {
        if (!initTTSRequest(UPD_ID_requestSetPitch))
            return;
        CHBString value;
        value.format(s_097104b0, pitch);
        requestSetParameter(TTSPAR_PITCH, value);
    } else {
        responseSetPitch(TTSRES_OUT_OF_RANGE);
        funcJobRemove(UPD_ID_requestSetPitch);
    }
}

void CTTSPresCtrl::requestSetSpeedInt(const unsigned &speed)
{
    CHBTrace trace(&d_09d07ddc);
    trace.info(s_097104b4, speed);
    if (!checkTTSReady(UPD_ID_requestSetSpeed))
        return;
    if (m_minSpeedValidity == TTS_DATA_VALID && m_maxSpeedValidity == TTS_DATA_VALID && speed <= getMaxSpeed() && speed >= getMinSpeed()) {
        if (!initTTSRequest(UPD_ID_requestSetSpeed))
            return;
        CHBString value;
        value.format(s_097104b0, speed);
        requestSetParameter(TTSPAR_SPEED, value);
    } else {
        responseSetSpeed(TTSRES_OUT_OF_RANGE);
        funcJobRemove(UPD_ID_requestSetSpeed);
    }
}

void CTTSPresCtrl::requestSetVolumeInt(const unsigned &volume)
{
    CHBTrace trace(&d_09d07de8);
    trace.info(s_097104d0, volume);
    if (!checkTTSReady(UPD_ID_requestSetVolume))
        return;
    if (m_minVolumeValidity == TTS_DATA_VALID && m_maxVolumeValidity == TTS_DATA_VALID && volume <= getMaxVolume() && volume >= getMinVolume()) {
        if (!initTTSRequest(UPD_ID_requestSetVolume))
            return;
        CHBString value;
        value.format(s_097104b0, volume);
        requestSetParameter(TTSPAR_VOLUME, value);
    } else {
        responseSetVolume(TTSRES_OUT_OF_RANGE);
        funcJobRemove(UPD_ID_requestSetVolume);
    }
}

void CTTSPresCtrl::requestSetVoiceInt(const CHBString &voice)
{
    CHBTrace trace(&d_09d07df4);
    if (trace.isEnabled(64))
        trace.debug(s_097104f0, voice.c_str());
    if (!checkTTSReady(UPD_ID_requestSetVoice))
        return;
    if (isVoiceAvailable(voice)) {
        if (!initTTSRequest(UPD_ID_requestSetVoice))
            return;
        requestSetParameter(TTSPAR_VOICEID, voice);
    } else {
        responseSetVoice(TTSRES_VOICE_NOT_SUPPORTED);
        funcJobRemove(UPD_ID_requestSetVoice);
    }
}

void CTTSPresCtrl::requestSetLanguageInt(const CHBString &language)
{
    CHBTrace trace(&d_09d07e0c);
    if (trace.isEnabled(64))
        trace.debug(s_0971050c, language.c_str(), m_domain.c_str());
    if (!checkTTSReady(UPD_ID_requestSetLanguage))
        return;
    if (checkLanguage(language)) {
        if (!initTTSRequest(UPD_ID_requestSetLanguage))
            return;
        m_requestedLanguage = language;
        m_currentParameter = TTSPAR_AVAILVOICEID;
        requestGetParameter();
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_09710538, language.c_str());
        responseSetLanguage(TTSRES_LANGUAGE_NOT_SUPPORTED);
        funcJobRemove(UPD_ID_requestSetLanguage);
    }
}

void CTTSPresCtrl::requestSetVoice(const CHBString &voice)
{
    CHBTrace trace(&d_09d07df4);
    if (trace.isEnabled(64))
        trace.debug(s_09711040, voice.c_str());
    funcJobAdd(TTSJOB_REQUEST_SET_VOICE, TTSJOB_SET, UPD_ID_requestSetVoice, TTSJOB_VALUE_STRING, voice.c_str());
}
