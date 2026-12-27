/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevice __asm__("d_09cdfedc");
extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sMixerCloseFailed[] __asm__("s_095575b8");
extern const char sPcmCloseFailed[] __asm__("s_095575fc");
extern const char sFragmentsExceed[] __asm__("s_0955811c");
extern const char sNoFragmentSize[] __asm__("s_09558194");
extern const char sLimitFragmentSize[] __asm__("s_095581f0");
extern const char sFragmentSizeExceeds[] __asm__("s_09558240");

struct SDivision {
    int quot;
    int rem;
};

struct CDivision : SDivision {
    CDivision(const SDivision &division) : SDivision(division) {}
    ~CDivision() {}
};

SDivision hbDiv(int numerator, int denominator) __asm__("FUN_0804cd74");
int sndMixerClose(void *handle) __asm__("FUN_0804a160");
int sndPcmClose(void *handle) __asm__("FUN_08049168");
const char *sndStrerror(int error) __asm__("FUN_0804c8dc");

bool CHBGWavePlayer::deallocate()
{
    bool done = false;
    int mixerError = 0;
    int pcmError = 0;
    CHBTrace trace(&traceDevice);
    m_deviceMutex.lock();
    if (m_mixer) {
        mixerError = sndMixerClose(m_mixer);
        if (mixerError < 0)
            trace.error(sMixerCloseFailed, m_instanceId, sndStrerror(mixerError));
    }
    if (m_pcm) {
        pcmError = sndPcmClose(m_pcm);
        if (pcmError < 0)
            trace.error(sPcmCloseFailed, m_instanceId, sndStrerror(mixerError));
    }
    if (mixerError == 0 && pcmError == 0)
        done = true;
    m_pcm = 0;
    m_mixer = 0;
    m_fragmentSize = 0;
    m_open = 0;
    m_deviceMutex.unlock();
    return done;
}

int CHBGWavePlayer::computeNoOfFragments(int bufferSize)
{
    CHBTrace trace(&traceJob);
    int size = m_limits.m_fragmentSize;
    int count = hbDiv(bufferSize, size).quot - 1;
    int configured = m_config->fragmentCount();
    if (m_config->fragmentCount() != -1) {
        if (m_config->fragmentSize() != -1) {
            if (bufferSize >= size * configured)
                count = configured;
            else
                trace.warning(sFragmentsExceed, m_instanceId, size, configured, size * configured, bufferSize);
        } else {
            trace.warning(sNoFragmentSize, m_instanceId);
        }
    }
    return count;
}

int CHBGWavePlayer::computeFragSize(const int maxSize)
{
    CHBTrace trace(&traceJob);
    int size = m_config->fragmentSize();
    if (size == -1) {
        size = maxSize >> 1;
    } else if (maxSize >= size) {
        int blocks = size >> 10;
        int rest = size - (blocks << 10);
        if (rest) {
            int missing = ((blocks + 1) << 10) - size;
            if (missing < rest && size + missing <= maxSize)
                size += missing;
            else
                size -= rest;
        }
        CDivision fragments = hbDiv(maxSize, size);
        if (fragments.quot <= 1) {
            size = maxSize >> 1;
            trace.warning(sLimitFragmentSize, m_instanceId, size);
        }
    } else {
        trace.warning(sFragmentSizeExceeds, m_instanceId, size, maxSize);
        size = maxSize >> 1;
    }
    return size;
}
