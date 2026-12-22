/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CHBMediaBrokerClientC2Ev=0x080b44a4 _ZN22CAudioManagementClientC2Ev=0x08391a80 _ZN15CMmeAudioSourceC1EP12CGMmeDevCtrl=0x083e2218 _ZTV15CMmeAudioSource=0x094fd6e0 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CMmeAudioSource.h"

extern const CHBTraceInfo traceAudioSource __asm__("d_09cda76c");
extern const char sEmpty[] __asm__("s_094fd70c");
extern const char sNot[] __asm__("s_094fd710");
extern const char sAvailability[] __asm__("s_094fd714");
extern const char sRegisteringSources[] __asm__("s_094fd73c");
extern const char sRegisteringSource[] __asm__("s_094fd758");
extern const char sAudioManagement[] __asm__("s_094fd7c4");
extern const char sLoadFailed[] __asm__("s_094fd7dc");

CLogicalDevice *createLogicalDevice(int type, int instance, CMmeAudioSource *client, int option) __asm__("FUN_083e2130");
CAudioRegistry *getAudioRegistry(const char *name) __asm__("FUN_0839075c");
int loadDeviceProxy(const char *name) __asm__("FUN_08085020");

CMmeAudioSource::CMmeAudioSource(CGMmeDevCtrl *devCtrl)
    : m_devCtrl(devCtrl),
      m_device(createLogicalDevice(devCtrl->config()->m_logDevType, devCtrl->config()->m_logDevInstance, this, 0)),
      m_registry(getAudioRegistry(sAudioManagement)), m_isAvailable(0)
{
    CHBTrace trace(&traceAudioSource);
    if (!loadDeviceProxy(m_devCtrl->config()->m_implementationName.c_str()))
        trace.error(sLoadFailed, m_devCtrl->config()->m_implementationName.c_str());
    m_devCtrl->setAudioState(0);
}

void CMmeAudioSource::registerSources()
{
    CHBTrace trace(&traceAudioSource);
    trace.info(sAvailability, m_device->isConnected() ? sEmpty : sNot, m_isAvailable ? sEmpty : sNot);
    int state = 0;
    if (!m_device->isConnected()) {
        if (m_isAvailable)
            state = 1;
    } else {
        state = m_isAvailable ? 3 : 2;
    }
    m_devCtrl->setAudioState(state);
    if (m_device->isConnected() && m_isAvailable) {
        int count = m_devCtrl->config()->m_devices.count();
        trace.info(sRegisteringSources, count);
        for (int i = 0; i < count; i++) {
            int source = m_devCtrl->config()->device(i).m_source;
            unsigned char fblockId = m_devCtrl->config()->device(i).m_fblockId;
            unsigned char instanceId = m_devCtrl->config()->device(i).m_instanceId;
            unsigned char sourceId = m_devCtrl->config()->device(i).m_sourceId;
            trace.info(sRegisteringSource, source, fblockId, instanceId, sourceId);
            m_registry->registerSource(source, fblockId, instanceId, sourceId);
        }
        m_devCtrl->setAudioState(4);
    }
}

int CMmeAudioSource::onAvailable()
{
    if (m_registry->isValid()) {
        m_isAvailable = m_registry->isAvailable();
        registerSources();
    }
}

void CMmeAudioSource::onDeviceEvent(const CLogicalDeviceEvent &event)
{
    switch (event.m_type) {
    case 11:
    case 12:
        registerSources();
        break;
    }
}
