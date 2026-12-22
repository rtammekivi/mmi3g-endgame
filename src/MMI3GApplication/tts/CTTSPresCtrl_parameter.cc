/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListI9CHBStringED1Ev=0x0804d4b0 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZN9CHBStringC1EPKc=0x08078040 _ZN8CTelListI9CHBStringEC1Ei=0x0806c468 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07cec __asm__("d_09d07cec");
extern const CHBTraceInfo d_09d07ce0 __asm__("d_09d07ce0");
extern const CHBTraceInfo d_09d07cb0 __asm__("d_09d07cb0");
extern const CHBTraceInfo d_09d07db8 __asm__("d_09d07db8");
extern const CHBTraceInfo d_09d07cd4 __asm__("d_09d07cd4");
extern const CHBTraceInfo d_09d07cf8 __asm__("d_09d07cf8");
extern const char s_0970fa78[] __asm__("s_0970fa78");
extern const char s_0970fa84[] __asm__("s_0970fa84");
extern const char s_0970faf8[] __asm__("s_0970faf8");
extern const char s_0970fb68[] __asm__("s_0970fb68");
extern const char s_0970fad0[] __asm__("s_0970fad0");
extern const char s_0971131c[] __asm__("s_0971131c");
extern const char s_097108c0[] __asm__("s_097108c0");
extern const char s_09711354[] __asm__("s_09711354");
extern const char s_09711380[] __asm__("s_09711380");
extern const char s_097113a8[] __asm__("s_097113a8");
extern const char s_097113dc[] __asm__("s_097113dc");
extern const char s_097113e4[] __asm__("s_097113e4");
extern const char s_09711408[] __asm__("s_09711408");
extern const char s_09711434[] __asm__("s_09711434");
extern const char s_09711488[] __asm__("s_09711488");
extern const char s_097114bc[] __asm__("s_097114bc");

void CTTSPresCtrl::requestGetParameter()
{
    CHBTrace trace(&d_09d07cec);
    const TTSParameterName &parameter = sParameterNames[m_currentParameter];
    if (m_currentParameter != parameter.m_id)
        hbFatal(1763, ttsPresCtrlFile, parameterNamesInconsistent);
    CHBString name;
    if (m_currentParameter == TTSPAR_AVAILVOICEID)
        name.format(s_0970fa78, parameter.m_name, m_requestedLanguage.isEmpty() ? m_language.c_str() : m_requestedLanguage.c_str());
    else
        name = parameter.m_name;
    if (trace.isEnabled(64))
        trace.debug(s_0970fa84, m_currentParameter, name.c_str(), m_domain.c_str());
    m_consumer.getDevice()->getParameter(&m_consumer, m_domain, name);
}

void CTTSPresCtrl::requestSetParameter(int id, const CHBString &value)
{
    CHBTrace trace(&d_09d07ce0);
    const TTSParameterName &parameter = sParameterNames[id];
    if (id != parameter.m_id)
        hbFatal(1795, ttsPresCtrlFile, parameterNamesInconsistent);
    m_value = value;
    m_currentParameter = id;
    if (trace.isEnabled(64))
        trace.debug(s_0970faf8, m_domain.c_str(), parameter.m_name, value.c_str());
    CTTSDevice *device = m_consumer.getDevice();
    device->setParameter(&m_consumer, m_domain, parameter.m_name, value);
}

void CTTSPresCtrl::repeatBusy()
{
    CHBTrace trace(&d_09d07cb0);
    const TTSParameterName &parameter = sParameterNames[m_currentParameter];
    if (m_currentParameter != parameter.m_id)
        hbFatal(1811, ttsPresCtrlFile, parameterNamesInconsistent);
    if (trace.isEnabled(64))
        trace.debug(s_0970fb68, m_domain.c_str(), parameter.m_name, m_value.c_str());
    CTTSDevice *device = m_consumer.getDevice();
    device->setParameter(&m_consumer, m_domain, parameter.m_name, m_value);
}

void CTTSPresCtrl::funcInternalGetRequest(int parameter)
{
    CHBTrace trace(&d_09d07db8);
    trace.info(s_0970fad0, sParameterNames[parameter].m_name);
    m_currentParameter = parameter;
    requestGetParameter();
}

void CTTSPresCtrl::setParameter()
{
    CHBTrace trace(&d_09d07cd4);
    trace.info(s_0971131c, m_currentParameter, sParameterNames[m_currentParameter].m_name);
    int value;
    switch (m_currentParameter) {
    case TTSPAR_NONE:
        break;
    case TTSPAR_SPEED:
        if (parseInt(m_value, value))
            setSpeed(value);
        break;
    case TTSPAR_VOLUME:
        if (parseInt(m_value, value))
            setVolume(value);
        break;
    case TTSPAR_PITCH:
        if (parseInt(m_value, value))
            setPitch(value);
        break;
    case TTSPAR_VOICEID:
        setVoice(m_value);
        if (!m_requestedLanguage.isEmpty())
            finishLanguageSetting();
        break;
    case TTSPAR_MINSPEED:
        if (parseInt(m_value, value))
            setMinSpeed(value);
        break;
    case TTSPAR_MAXSPEED:
        if (parseInt(m_value, value))
            setMaxSpeed(value);
        break;
    case TTSPAR_MINVOLUME:
        if (parseInt(m_value, value))
            setMinVolume(value);
        break;
    case TTSPAR_MAXVOLUME:
        if (parseInt(m_value, value))
            setMaxVolume(value);
        break;
    case TTSPAR_MINPITCH:
        if (parseInt(m_value, value))
            setMinPitch(value);
        break;
    case TTSPAR_MAXPITCH:
        if (parseInt(m_value, value))
            setMaxPitch(value);
        break;
    case TTSPAR_LANG:
        if (m_languageValidity != TTS_DATA_VALID || m_value != m_language) {
            if (trace.isEnabled(64))
                trace.debug(s_097108c0, m_value.c_str());
            setLanguage(m_value);
        }
        break;
    case TTSPAR_AVAILLANG:
        parseString2List(m_value, m_languages);
        notifyListChanged(TTS_NOTIFY_LANGUAGES);
        break;
    case TTSPAR_AVAILVOICEID:
        parseString2List(m_value, m_voices);
        notifyListChanged(TTS_NOTIFY_VOICES);
        break;
    default:
        trace.error(s_09711354, m_currentParameter);
        hbFatal(1926, ttsPresCtrlFile, s_09711380);
        return;
    }
}

void CTTSPresCtrl::getParameter(const CHBString &value)
{
    CHBTrace trace(&d_09d07cf8);
    if (trace.isEnabled(64))
        trace.debug(s_097113a8, m_currentParameter, value.c_str());
    int parameter = m_currentParameter;
    CHBString error(s_097113dc);
    if (value == error)
        trace.error(s_097113e4);
    if (m_currentParameter == TTSPAR_AVAILVOICEID && m_requestedLanguage.length()) {
        CTTSStringList voices(3);
        parseString2List(value, voices);
        if (voices.count() > 0) {
            trace.warning(s_09711408, voices[0].c_str());
            funcJobAdd(TTSJOB_INTERNAL_SET_REQUEST, TTSJOB_SET, TTSPAR_VOICEID, TTSJOB_VALUE_STRING, voices[0].c_str());
        } else {
            if (m_initializing) {
                trace.error(s_09711434, m_requestedLanguage.c_str());
                m_initializing = 0;
                funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_SPEED, TTSJOB_VALUE_NONE, 0);
            } else {
                sendResponse(TTSRES_LANGUAGE_NOT_SUPPORTED);
            }
            m_sisLanguage = emptyTTSString;
            m_requestedLanguage = emptyTTSString;
        }
        funcJobRemove(parameter);
        return;
    }
    if (m_currentParameter > 0) {
        m_value = value;
        setParameter();
    } else {
        m_currentParameter = TTSPAR_AVAILLANG;
    }
    if (m_initializing) {
        initTTS();
    } else if (++m_currentParameter <= TTSPAR_AVAILVOICEID) {
        trace.info(s_09711488, m_currentParameter);
        funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, m_currentParameter, TTSJOB_VALUE_NONE, 0);
    } else {
        trace.info(s_097114bc);
        m_currentParameter = TTSPAR_NONE;
        checkSISLanguage();
    }
    funcJobRemove(parameter);
}
