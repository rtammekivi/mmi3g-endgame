/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CWaveFileConfigC1Ev=0x0854435c _ZN15CWaveFileConfigC1ERKS_=0x085446f0 _ZN15CWaveFileConfigD1Ev=0x0804d764 _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN17CWaveDeviceConfigC1ERKS_=0x085433cc _ZN17CWaveDeviceConfigD1Ev=0x0804d7d4 _ZN21CWaveDeviceConfigListC1ERKS_=0x085434ec _ZN21CWaveDeviceConfigListD1Ev=0x08543414 _ZN13CWaveHWConfigC1Eh17CWaveDeviceConfigRK18CWaveFileConfigMap=0x085465c4 _ZN13CWaveHWConfigD1Ev=0x08544f38 _ZN16CWaveHWConfigMapD1Ev=0x08544e68 _ZN18CWaveFileConfigMapD1Ev=0x08544e38 _ZTV18CGWavePlayerConfig=0x09554e90 _ZN18CGWavePlayerConfigD1Ev=0x08546464 _ZN18CGWavePlayerConfigD0Ev=0x08546384 */
#include "CHBTrace.h"
#include "CGWavePlayerConfig.h"

extern const CHBTraceInfo traceConfig __asm__("d_09cdfe64");
extern const char s_file[] __asm__("s_09554ec8");
extern const char s_invalid[] __asm__("s_09555098");
extern const char s_invalidIndex[] __asm__("s_095550a0");
extern const char s_insertFailed[] __asm__("s_09555518");
extern const char s_noConfig[] __asm__("s_09555574");
extern const char s_instance[] __asm__("s_09555600");
extern const char s_channels[] __asm__("s_09555648");
extern const char s_threadName[] __asm__("s_09555698");

CWaveDeviceConfigList CGWavePlayerConfig::getDevices(int samplerate, unsigned variant)
{
    CHBTrace trace(&traceConfig);
    CWaveDeviceConfigList devices(m_devices);
    if (variant - 1 > 1)
        devices.clear();
    devices.squeeze();
    return devices;
}

CWaveFileConfig CGWavePlayerConfig::getFile(unsigned char index)
{
    CHBTrace trace(&traceConfig);
    int position = m_files.find(index);
    CWaveFileConfig file;
    file.m_name = CHBString(s_invalid);
    if (position != -1) {
        file = m_files.at(position);
    } else {
        hbAssertFailed(623, s_file);
        trace.error(s_invalidIndex, index);
    }
    return file;
}

CGWavePlayerConfig::~CGWavePlayerConfig()
{
    CHBTrace trace(&traceConfig);
    for (int i = 0; i < m_hwConfigs.count(); i++)
        delete m_hwConfigs.entry(i).m_config;
    m_hwConfigs.clear();
    m_hwConfigs.squeeze();
    m_files.clear();
    m_files.squeeze();
}

CWaveHWConfig &CGWavePlayerConfig::getHWConfig(unsigned char instanceId, const CWaveDeviceConfig &device)
{
    CHBTrace trace(&traceConfig);
    int position = m_hwConfigs.find(instanceId);
    if (position == -1) {
        CWaveHWConfig *created = new CWaveHWConfig(instanceId, device, m_files);
        if (!m_hwConfigs.insert(instanceId, created))
            trace.error(s_insertFailed);
        position = m_hwConfigs.find(instanceId);
        if (position == -1)
            trace.error(s_noConfig);
    }
    CWaveHWConfig *config = m_hwConfigs.at(position);
    if (config) {
        trace.info(s_instance, instanceId, config->card(), config->device());
        trace.info(s_channels, config->channels(), config->resource().c_str());
        trace.info(s_threadName, config->threadName().c_str());
        return *config;
    }
    hbAssertFailed(594, s_file);
    return m_defaultHWConfig;
}
