/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZNK8CTelListI7CTTSJobEixEi=0x089a8418 _ZN8CTelListI7CTTSJobE6appendERKS0_=0x089a8a0c _ZN8CTelListI7CTTSJobE6removeEii=0x089a8a28 _ZN8CTelListI7CTTSJobE6insertEiiRKS0_=0x089a88a0 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07d7c __asm__("d_09d07d7c");
extern const CHBTraceInfo d_09d07d88 __asm__("d_09d07d88");
extern const CHBTraceInfo d_09d07d94 __asm__("d_09d07d94");
extern const CHBTraceInfo d_09d07da0 __asm__("d_09d07da0");
extern const CHBTraceInfo d_09d07dac __asm__("d_09d07dac");
extern const char s_0970fdcc[] __asm__("s_0970fdcc");
extern const char s_0970fdf4[] __asm__("s_0970fdf4");
extern const char s_0970fe0c[] __asm__("s_0970fe0c");
extern const char s_0970fe24[] __asm__("s_0970fe24");
extern const char s_0970fe38[] __asm__("s_0970fe38");
extern const char s_0970fe4c[] __asm__("s_0970fe4c");
extern const char s_0970fe60[] __asm__("s_0970fe60");
extern const char s_0970fe74[] __asm__("s_0970fe74");
extern const char s_0970fe90[] __asm__("s_0970fe90");
extern const char s_0970feac[] __asm__("s_0970feac");
extern const char s_0970feb4[] __asm__("s_0970feb4");
extern const char s_0970febc[] __asm__("s_0970febc");
extern const char s_0970fec4[] __asm__("s_0970fec4");
extern const char s_0970fecc[] __asm__("s_0970fecc");
extern const char s_0970fed4[] __asm__("s_0970fed4");
extern const char s_0970fed8[] __asm__("s_0970fed8");
extern const char s_0970fee4[] __asm__("s_0970fee4");
extern const char s_0970fef0[] __asm__("s_0970fef0");
extern const char s_0970fef8[] __asm__("s_0970fef8");
extern const char s_0970ff00[] __asm__("s_0970ff00");
extern const char s_0970ff08[] __asm__("s_0970ff08");
extern const char s_0970ff10[] __asm__("s_0970ff10");
extern const char s_0970ff14[] __asm__("s_0970ff14");
extern const char s_0970ff30[] __asm__("s_0970ff30");
extern const char s_0970ff40[] __asm__("s_0970ff40");
extern const char s_0970ff6c[] __asm__("s_0970ff6c");
extern const char s_0970ff98[] __asm__("s_0970ff98");
extern const char s_0970ffd8[] __asm__("s_0970ffd8");
extern const char s_09710568[] __asm__("s_09710568");
extern const char s_09710598[] __asm__("s_09710598");
extern const char s_097105a8[] __asm__("s_097105a8");
extern const char s_097105d8[] __asm__("s_097105d8");
extern const char s_09710608[] __asm__("s_09710608");
extern const char s_09710638[] __asm__("s_09710638");
extern const char s_09710664[] __asm__("s_09710664");
extern const char s_09710694[] __asm__("s_09710694");
extern const char s_097106c4[] __asm__("s_097106c4");
extern const char s_097106f0[] __asm__("s_097106f0");
extern const char s_09710728[] __asm__("s_09710728");
extern const char s_09710764[] __asm__("s_09710764");
extern const char s_09710794[] __asm__("s_09710794");
extern const char s_097107d4[] __asm__("s_097107d4");
extern const char s_0971081c[] __asm__("s_0971081c");
extern const char s_09710864[] __asm__("s_09710864");
extern const char s_097108b4[] __asm__("s_097108b4");

void CTTSPresCtrl::funcJobDebug(const CHBString &caller)
{
    CHBTrace trace(&d_09d07d7c);
    CHBString job;
    CHBString jobParameter;
    CHBString value;
    CHBString line;
    m_jobMutex.lock();
    for (int i = 0; i < m_jobs.count(); i++) {
        job.format(s_0970fdcc, caller.c_str(), m_jobs.count(), i);
        switch (m_jobs[i].m_type) {
        case TTSJOB_REQUEST_AUDIO_TRIGGER:
            job += s_0970fdf4;
            break;
        case TTSJOB_REQUEST_SET_LANGUAGE:
            job += s_0970fe0c;
            break;
        case TTSJOB_REQUEST_SET_VOICE:
            job += s_0970fe24;
            break;
        case TTSJOB_REQUEST_SET_VOLUME:
            job += s_0970fe38;
            break;
        case TTSJOB_REQUEST_SET_SPEECH:
            job += s_0970fe4c;
            break;
        case TTSJOB_REQUEST_SET_PITCH:
            job += s_0970fe60;
            break;
        case TTSJOB_INTERNAL_GET_REQUEST:
            job += s_0970fe74;
            break;
        case TTSJOB_INTERNAL_SET_REQUEST:
            job += s_0970fe90;
            break;
        }
        switch (m_jobs[i].m_direction) {
        case TTSJOB_SET:
            job += s_0970feac;
            jobParameter.format(s_0970feb4, job.c_str(), sParameterNames[m_jobs[i].m_parameter].m_name);
            break;
        case TTSJOB_GET:
            job += s_0970febc;
            jobParameter.format(s_0970fec4, job.c_str(), sParameterNames[m_jobs[i].m_parameter].m_name);
            break;
        case TTSJOB_ERR:
            job += s_0970fecc;
            jobParameter.format(s_0970fed4, job.c_str());
            break;
        }
        switch (m_jobs[i].m_state) {
        case TTSJOB_RUNNING:
            jobParameter += s_0970fed8;
            break;
        case TTSJOB_WAITING:
            jobParameter += s_0970fee4;
            break;
        }
        switch (m_jobs[i].m_valueType) {
        case TTSJOB_VALUE_STRING:
            value.format(s_0970fef0, m_jobs[i].m_stringValue.c_str());
            break;
        case TTSJOB_VALUE_INT:
            value.format(s_0970fef8, m_jobs[i].m_intValue);
            break;
        case TTSJOB_VALUE_NONE:
            value.format(s_0970ff00);
            break;
        }
        line.format(s_0970ff08, jobParameter.c_str(), value.c_str());
        trace.info(s_0970ff10, line.c_str());
    }
    m_jobMutex.unlock();
}

int CTTSPresCtrl::funcJobGet(unsigned &parameter)
{
    CHBTrace trace(&d_09d07d88);
    trace.info(s_0970ff14);
    m_jobMutex.lock();
    if (m_jobs.count() == 0)
        return TTSJOB_ERR;
    parameter = m_jobs[0].m_parameter;
    return m_jobs[0].m_direction;
}

void CTTSPresCtrl::funcJobRemove(int parameter)
{
    CHBTrace trace(&d_09d07d94);
    funcJobDebug(s_0970ff30);
    if (parameter != 123)
        m_jobTimer.stop();
    m_jobMutex.lock();
    if (m_jobs.count() > 0) {
        if (m_jobs[0].m_direction == TTSJOB_SET && parameter == m_jobs[0].m_parameter)
            trace.info(s_0970ff40);
        else if (m_jobs[0].m_direction == TTSJOB_GET && parameter == m_jobs[0].m_parameter)
            trace.info(s_0970ff6c);
        else
            trace.warning(s_0970ff98, m_jobs[0].m_direction, m_jobs[0].m_parameter, parameter, m_jobs[0].m_intValue);
        m_jobs.removeAt(0);
    } else {
        trace.error(s_0970ffd8);
    }
    m_jobMutex.unlock();
    funcJobProcess();
}

void CTTSPresCtrl::funcJobProcess()
{
    CHBTrace trace(&d_09d07da0);
    m_jobMutex.lock();
    int count = m_jobs.count();
    m_jobMutex.unlock();
    if (count <= 0) {
        trace.info(s_09710568);
    } else {
        m_jobMutex.lock();
        int type = m_jobs[0].m_type;
        int state = m_jobs[0].m_state;
        CHBString value(m_jobs[0].m_stringValue);
        unsigned intValue = m_jobs[0].m_intValue;
        int parameter = m_jobs[0].m_parameter;
        m_jobMutex.unlock();
        funcJobDebug(s_09710598);
        if (state == TTSJOB_RUNNING) {
            trace.info(s_097105a8);
        } else {
            m_jobTimer.start(TTS_JOB_TIMEOUT, 1);
            switch (type) {
            case TTSJOB_REQUEST_AUDIO_TRIGGER:
                trace.info(s_097105d8);
                m_jobTimer.stop();
                break;
            case TTSJOB_REQUEST_SET_LANGUAGE:
                trace.info(s_09710608);
                requestSetLanguageInt(value);
                break;
            case TTSJOB_REQUEST_SET_VOICE:
                trace.info(s_09710638);
                requestSetVoiceInt(value);
                break;
            case TTSJOB_REQUEST_SET_VOLUME:
                trace.info(s_09710664);
                requestSetVolumeInt(intValue);
                break;
            case TTSJOB_REQUEST_SET_SPEECH:
                trace.info(s_09710694);
                requestSetSpeedInt(intValue);
                break;
            case TTSJOB_REQUEST_SET_PITCH:
                trace.info(s_097106c4);
                requestSetPitchInt(intValue);
                break;
            case TTSJOB_INTERNAL_GET_REQUEST:
                trace.info(s_097106f0, parameter);
                funcInternalGetRequest(parameter);
                break;
            case TTSJOB_INTERNAL_SET_REQUEST:
                trace.info(s_09710728, parameter, value.c_str());
                funcInternalSetRequest(parameter, value);
                break;
            }
            trace.info(s_09710764);
            m_jobMutex.lock();
            if (m_jobs.count() > 0)
                m_jobs[0].m_state = TTSJOB_RUNNING;
            m_jobMutex.unlock();
        }
    }
}

void CTTSPresCtrl::funcJobAdd(int type, int direction, int parameter, int valueType, const char *value)
{
    CHBTrace trace(&d_09d07dac);
    m_newJob.m_type = type;
    m_newJob.m_direction = direction;
    m_newJob.m_parameter = parameter;
    m_newJob.m_valueType = valueType;
    m_newJob.m_state = TTSJOB_WAITING;
    int valid = 1;
    if (direction == TTSJOB_SET) {
        if (valueType == TTSJOB_VALUE_STRING && value == 0) {
            trace.warning(s_09710794);
            sendResponse(m_newJob.m_parameter, TTSRES_ERROR);
            valid = 0;
        } else if (valueType == TTSJOB_VALUE_STRING) {
            m_newJob.m_stringValue += value;
        } else if (valueType == TTSJOB_VALUE_INT) {
            m_newJob.m_intValue = (int)value;
        }
    }
    if (valid) {
        m_jobMutex.lock();
        if (direction == TTSJOB_GET) {
            if (m_jobs.count() <= 0) {
                trace.info(s_097107d4);
                m_jobs.insert(0, 1, m_newJob);
            } else {
                trace.info(s_0971081c);
                m_jobs.insert(1, 1, m_newJob);
            }
        } else {
            trace.info(s_09710864);
            m_jobs.append(m_newJob);
        }
        m_jobMutex.unlock();
        m_newJob.m_stringValue.truncate(0);
        funcJobDebug(s_097108b4);
        funcJobProcess();
    }
}
