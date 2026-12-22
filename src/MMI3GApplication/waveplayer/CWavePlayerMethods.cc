/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostPropertyCtlC2Ev=0x080ab738 _ZN17CMostNotificationC2Ev=0x08098884 _ZN11CMostSourceC1EiRK10CMostRange=0x0809ca50 _ZN13CMostWordItemC1EiRK10CMostRange=0x0809cc98 _ZN18CSrcActivityMethodC1Ev=0x08551814 _ZN20CSynDataInfoPropertyC1Ev=0x08551b58 _ZN18CWaveSetUpPropertyC1Ev=0x08551dc0 _ZN24CWaveSynthesizerPropertyC1Ev=0x08552470 _ZTV18CSrcActivityMethod=0x0955a76c _ZTV20CSynDataInfoProperty=0x0955a880 _ZTV18CWaveSetUpProperty=0x0955a8f8 _ZTV24CWaveSynthesizerProperty=0x0955a9e8 */
#include "CWavePlayerMethods.h"

CSrcActivityMethod::CSrcActivityMethod()
    : m_activity(0, activityRange), m_source(0, byteRange)
{
    m_valid = 1;
    m_instance = 0;
    m_enabled = 1;
    m_functionId = 0x103;
    m_13c = 0;
    m_124 = 0;
    m_138 = 0;
    m_opTypes = 0x9804;
    m_status.setCount(2);
    m_status.append(&m_source);
    m_status.append(&m_activity);
    m_set.setCount(0);
    m_get.setCount(2);
    m_get.append(&m_source);
    m_get.append(&m_activity);
    m_result.setCount(0);
    m_error.set(2, 0);
}

CSynDataInfoProperty::CSynDataInfoProperty()
    : m_first(0, byteRange), m_second(0, byteRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0x116;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9002;
    m_status.setCount(2);
    m_status.append(&m_second);
    m_status.append(&m_first);
    m_set.setCount(0);
    m_get.setCount(0);
    m_result.setCount(1);
    m_error.set(2, 0);
}

CWaveSetUpProperty::CWaveSetUpProperty()
    : m_mode(0, setUpModeRange), m_channel(0, setUpChannelRange), m_index(0, byteRange), m_repeatCount(0, wordRange), m_pauseTime(0, wordRange), m_pulsTime(0, byteRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0x200;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9005;
    m_status.setCount(4);
    m_status.append(&m_index);
    m_status.append(&m_repeatCount);
    m_status.append(&m_pulsTime);
    m_status.append(&m_pauseTime);
    m_set.setCount(4);
    m_set.append(&m_index);
    m_set.append(&m_repeatCount);
    m_set.append(&m_pulsTime);
    m_set.append(&m_pauseTime);
    m_get.setCount(4);
    m_get.append(&m_index);
    m_get.append(&m_repeatCount);
    m_get.append(&m_pulsTime);
    m_get.append(&m_pauseTime);
    m_result.setCount(0);
    m_error.set(4, 0);
}

CWaveSynthesizerProperty::CWaveSynthesizerProperty()
    : m_waveForm(0, waveFormRange), m_samplerate(0, samplerateRange), m_frequency(0, frequencyRange), m_channel(0, synthesizerChannelRange), m_voice(0, voiceRange)
{
    m_valid = 1;
    m_state.m_valid = 1;
    m_instance = 0;
    m_state.m_enabled = 1;
    m_enabled = 1;
    m_functionId = 0x202;
    m_state.m_pending = 0;
    m_state.m_error = 0;
    m_opTypes = 0x9004;
    m_status.setCount(3);
    m_status.append(&m_waveForm);
    m_status.append(&m_samplerate);
    m_status.append(&m_frequency);
    m_set.setCount(0);
    m_get.setCount(3);
    m_get.append(&m_waveForm);
    m_get.append(&m_samplerate);
    m_get.append(&m_frequency);
    m_result.setCount(0);
    m_error.set(3, 0);
}
