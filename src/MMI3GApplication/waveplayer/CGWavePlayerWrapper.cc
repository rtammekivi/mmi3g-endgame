/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CWaveDeviceConfigC1Ev=0x085432d4 _ZN17CWaveDeviceConfigC1ERKS_=0x085433cc _ZN17CWaveDeviceConfigD1Ev=0x0804d7d4 _ZdlPv=0x0807e414 _ZN21CWaveDeviceConfigListC1Ev=0x085433f4 _ZN21CWaveDeviceConfigListD1Ev=0x08543414 _ZN19CGWavePlayerDevImplC1EhR13CWaveHWConfig=0x0854aca4 _ZN14CWavePlayerMapC1Ev=0x08543848 _ZN14CWavePlayerMapD1Ev=0x085437f0 _ZN20CMOSTServiceProviderC2Ev=0x08075388 _ZN20CMOSTServiceProviderD2Ev=0x080753b4 _ZN20CMOSTServiceObserverC2Ev=0x08c55ea4 _ZN20CMOSTServiceObserverD2Ev=0x08c55ed0 _ZN18CGWavePlayerConfigC1Ev=0x08545780 _ZN18CGWavePlayerConfigD1Ev=0x08546464 _ZTV19CGWavePlayerWrapper=0x09554c94 _ZN19CGWavePlayerWrapperC1EPKv=0x08543e14 _ZN19CGWavePlayerWrapperD1Ev=0x08543abc _ZN19CGWavePlayerWrapperD0Ev=0x08543a00 _ZThn20_N19CGWavePlayerWrapperD1Ev=0x08543ab0 _ZThn20_N19CGWavePlayerWrapperD0Ev=0x085439f4 */
#include "CHBTrace.h"
#include "CGWavePlayerWrapper.h"

enum { RATE_LOW = 11025, RATE_MIDDLE = 22050, RATE_HIGH = 44100 };
enum { CONFIG_PREFERRED = 1, CONFIG_FALLBACK = 2 };

extern const CHBTraceInfo traceWrapper __asm__("d_09cdfe44");
extern const char s_creating[] __asm__("s_09554ce0");
extern const char s_device[] __asm__("s_09554d30");
extern const char s_threadName[] __asm__("s_09554d94");

static inline int isRateLeft(int variant, int samplerate, int lastVariant, int lastRate)
{
    return variant == lastVariant && samplerate != lastRate;
}

CGWavePlayerWrapper::CGWavePlayerWrapper(const void *configuration)
{
    CHBTrace trace(&traceWrapper);
    m_config.load(configuration);
    unsigned count = m_config.instanceCount();
    CGWavePlayerDevImpl *player = 0;
    CWaveDeviceConfigList devices;
    int samplerate = RATE_LOW;
    int variant = CONFIG_PREFERRED;
    CWaveDeviceConfig device;
    for (unsigned char instanceId = 1; instanceId <= count; instanceId++) {
        while (devices.isEmpty()) {
            devices = m_config.getDevices(samplerate, variant);
            if (devices.isEmpty() && variant != CONFIG_FALLBACK) {
                variant = CONFIG_FALLBACK;
            } else if (devices.isEmpty() && isRateLeft(variant, samplerate, CONFIG_FALLBACK, RATE_HIGH)) {
                variant = CONFIG_PREFERRED;
                if (samplerate != RATE_LOW)
                    samplerate = RATE_HIGH;
                else
                    samplerate = RATE_MIDDLE;
            }
        }
        if (devices.count() != 0) {
            trace.info(s_creating, instanceId);
            device = devices.at(0);
            trace.info(s_device, device.m_resource.c_str(), device.m_channels, device.m_card, device.m_device);
            trace.info(s_threadName, device.m_threadName.c_str());
            player = new CGWavePlayerDevImpl(instanceId, m_config.getHWConfig(instanceId, device));
            m_players.insert(instanceId, player);
            devices.remove(0, 0);
        }
    }
    for (unsigned char i = 1; i <= m_players.count(); i++) {
        int position = m_players.find(i);
        if (position != -1)
            m_players.at(position)->start();
    }
}

CGWavePlayerWrapper::~CGWavePlayerWrapper()
{
    unsigned char instanceId = 0;
    do {
        int position = m_players.find(instanceId);
        if (position != -1)
            delete m_players.at(position);
        instanceId++;
    } while (instanceId <= m_config.instanceCount());
}
