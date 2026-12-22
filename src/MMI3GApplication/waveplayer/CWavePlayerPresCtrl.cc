/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CWavePlayerPresCtrl.h"

extern const CHBTraceInfo processEventTrace __asm__("d_09d08910");
extern const CHBTraceInfo playWaveTrace __asm__("d_09d088d4");
extern const char s_functionId[] __asm__("s_09719404");
extern const char s_deviceError[] __asm__("s_09719434");
extern const char s_settingUp[] __asm__("s_0971945c");
extern const char s_notConnected[] __asm__("s_09719490");

void CWavePlayerPresCtrl::processEvent(const CWavePlayerEvent &event)
{
    CHBTrace trace(&processEventTrace);
    if (trace.isEnabled(64))
        trace.debug(s_functionId, event.m_functionId, event.m_reason, m_instance);
    if (event.reason() == 7 || event.reason() == 1) {
        switch (event.m_functionId) {
        case 0x200:
            processSetUp();
            break;
        case 0x201:
            processPlay();
            break;
        }
    } else {
        trace.error(s_deviceError);
    }
}

void CWavePlayerPresCtrl::playWave(const int channel, const unsigned wave)
{
    CHBTrace trace(&playWaveTrace);
    if (channel != m_channel || wave != m_wave) {
        if (m_device->isConnected() == 1) {
            m_channel = channel;
            m_wave = wave;
            trace.info(s_settingUp, channel, m_instance);
            CWavePlayerSetUpProperty *setUp = m_device->setUp();
            setUp->setWave(wave);
            setUp->setChannel(channel + 1);
            setUp->setPriority(10);
            setUp->setMode(0);
            setUp->send();
            setState(2);
        } else {
            trace.warning(s_notConnected, m_instance);
        }
    } else {
        CWavePlayerPlayProperty *play = m_device->play();
        play->setCommand(2);
        play->send();
        setState(3);
    }
}
