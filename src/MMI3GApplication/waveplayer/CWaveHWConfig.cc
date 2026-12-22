/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CWaveFileConfigC1Ev=0x0854435c _ZN15CWaveFileConfigC1ERKS_=0x085446f0 _ZN15CWaveFileConfigD1Ev=0x0804d764 _ZdlPv=0x0807e414 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN13CWaveHWConfigC1Ev=0x08544f80 _ZN13CWaveHWConfigC1Eh17CWaveDeviceConfigRK18CWaveFileConfigMap=0x085465c4 _ZTV13CWaveHWConfig=0x09554e2c _ZN18CWaveFileConfigMapC1Ev=0x08544ec0 _ZN18CWaveFileConfigMapC1ERKS_=0x08545b70 _ZN18CMOSTChannelConfigC1Ev=0x081c419c _ZN18CMOSTChannelConfigC1ERKS_=0x081c4e1c _ZN18CMOSTChannelConfigD1Ev=0x081c412c _ZN17CMOSTChannelSetUpC1ERK9CHBStringiS2_iii=0x081c3bcc _ZN17CMOSTChannelSetUpD1Ev=0x081c3cc4 _ZN15CMOSTWaveDeviceC1EiPKciRK18CMOSTChannelConfig=0x0854b53c */
#include "CHBTrace.h"
#include "CGWavePlayerConfig.h"

struct SFileStatus {
    int m_0[18];
};

int *errorNumber() __asm__("FUN_0804acc0");
int openFile(const char *name, int flags, ...) __asm__("FUN_0804cc5c");
int fileStatus(const char *name, SFileStatus *status) __asm__("FUN_0804c55c");
char *currentDirectory(char *buffer, unsigned size) __asm__("FUN_0804bdec");
char *errorText(int error) __asm__("FUN_080491bc");
void hbDelay(int milliseconds) __asm__("FUN_08080784");

enum { MAX_PATH_SIZE = 1025 };
enum { OPEN_RETRIES = 5 };

extern const CHBTraceInfo traceHWConfig __asm__("d_09cdfe58");
extern const char s_file[] __asm__("s_09554ec8");
extern const char s_retryFailed[] __asm__("s_09554ee0");
extern const char s_retryGivenUp[] __asm__("s_09554f4c");
extern const char s_loopFileFailed[] __asm__("s_09554fac");
extern const char s_notLoopable[] __asm__("s_09554ff4");
extern const char s_illegalLoop[] __asm__("s_09555038");
extern const char s_openFailed[] __asm__("s_095552c4");
extern const char s_accessFailed[] __asm__("s_0955531c");
extern const char s_subsystem[] __asm__("s_09555370");
extern const char s_card[] __asm__("s_09555380");
extern const char s_resource[] __asm__("s_095553d0");
extern const char s_channels[] __asm__("s_09555414");
extern const char s_timeout[] __asm__("s_09555464");
extern const char s_zeroDivisor[] __asm__("s_095554b8");

static inline int isRetryNeeded(int file, unsigned attempt, unsigned limit)
{
    return file == -1 && attempt <= limit;
}

static inline int isLoopPart(int part, int last)
{
    return part >= 0 && part <= last;
}

int CWaveHWConfig::getFileRetry(const char *name)
{
    int file = -1;
    unsigned char attempt = 1;
    int step = 100;
    int limit = OPEN_RETRIES;
    CHBTrace trace(&traceHWConfig);
    if (name == 0) {
        hbAssertFailed(235, s_file);
    } else {
        do {
            hbDelay(step * attempt);
            int *error = errorNumber();
            *error = 0;
            file = openFile(name, 0);
            if (file == -1) {
                char *buffer = new char[MAX_PATH_SIZE];
                trace.warning(s_retryFailed, name, currentDirectory(buffer, MAX_PATH_SIZE), attempt, errorText(*error));
                if (buffer)
                    delete[] buffer;
            }
            attempt++;
        } while (isRetryNeeded(file, attempt, limit));
    }
    if (file == -1)
        trace.error(s_retryGivenUp, name);
    return file;
}

int CWaveHWConfig::getLoopFile(int position, int part)
{
    int file = -1;
    CHBTrace trace(&traceHWConfig);
    if (position != -1 && position < m_files.count() && isLoopPart(part, WAVE_LOOP_PARTS - 1)) {
        CWaveFileConfig config(m_files.at(position));
        if (config.m_kind == WAVE_FILE_LOOP && config.m_parts.count() == WAVE_LOOP_PARTS) {
            const char *name = config.m_parts.at(part).c_str();
            file = openFile(name, 0);
            if (file == -1)
                trace.error(s_loopFileFailed, name);
        } else {
            trace.warning(s_notLoopable);
        }
    } else {
        trace.error(s_illegalLoop, position, part);
    }
    return file;
}

CWaveHWConfig::CWaveHWConfig()
    : m_card(0), m_device(0), m_instanceId(0), m_channels(0), m_timeout(0), m_timeoutDivisor(0), m_samplerate(0),
      m_fragmentSize(0), m_fragments(-1), m_buffers(-1)
{
}

int CWaveHWConfig::samplerate(unsigned char index)
{
    int rate = m_samplerate;
    int position = m_files.find(index);
    if (position != -1) {
        rate = m_files.at(position).m_samplerate;
        if (rate == 0)
            rate = m_samplerate;
    }
    return rate;
}

int CWaveHWConfig::getFile(unsigned char index)
{
    CHBTrace trace(&traceHWConfig);
    int file = -1;
    int position = m_files.find(index);
    if (position != -1) {
        CWaveFileConfig config(m_files.at(position));
        const char *name = config.m_name.c_str();
        int *error = errorNumber();
        *error = 0;
        int opened = openFile(name, 0);
        if (opened == -1) {
            char *buffer = new char[MAX_PATH_SIZE];
            trace.warning(s_openFailed, name, currentDirectory(buffer, MAX_PATH_SIZE), errorText(*error));
            getFileRetry(name);
            if (buffer)
                delete[] buffer;
        } else {
            file = opened;
        }
    }
    return file;
}

bool CWaveHWConfig::isIndexAccessible(unsigned char index)
{
    CHBTrace trace(&traceHWConfig);
    bool accessible = false;
    int position = m_files.find(index);
    if (position != -1) {
        const char *name = m_files.at(position).m_name.c_str();
        int *error = errorNumber();
        *error = 0;
        SFileStatus status;
        if (fileStatus(name, &status) != -1)
            accessible = true;
        else
            trace.warning(s_accessFailed, *error, errorText(*error), name);
    }
    return accessible;
}

CMOSTWaveDevice *CWaveHWConfig::createDevice()
{
    return new CMOSTWaveDevice(m_instanceId, s_subsystem, 0, CMOSTChannelConfig(m_channelConfig));
}

CWaveHWConfig::CWaveHWConfig(unsigned char instanceId, CWaveDeviceConfig device,
                             const CWaveFileConfigMap &files)
    : m_card(device.m_card), m_device(device.m_device), m_instanceId(instanceId), m_resource(device.m_resource),
      m_channels(device.m_channels), m_threadName(device.m_threadName), m_files(files), m_timeout(device.m_timeout),
      m_timeoutDivisor(device.m_timeoutDivisor), m_samplerate(device.m_samplerate),
      m_fragmentSize(device.m_fragmentSize), m_fragments(device.m_fragments), m_buffers(device.m_buffers)
{
    CHBTrace trace(&traceHWConfig);
    trace.info(s_card, m_card, m_device, m_instanceId);
    trace.info(s_resource, m_resource.c_str());
    trace.info(s_channels, m_channels, m_threadName.c_str());
    trace.info(s_timeout, m_timeout, m_timeoutDivisor);
    if (m_timeoutDivisor == 0) {
        trace.warning(s_zeroDivisor);
        m_timeoutDivisor = 1;
    }
    m_channelConfig.insert(1, CMOSTChannelSetUp(m_resource.c_str(), m_channels, m_resource.c_str(), 0, 1, 0));
}
