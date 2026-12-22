/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CWavePlayEventC1EiRK13SWaveThreadIdh=0x0854b59c _ZN10CWaveSetUpC1Ev=0x0854ebf4 _ZN10CWaveSetUpD1Ev=0x0854ec64 __udivsi3_i4=0x0804a33c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDevice __asm__("d_09cdfedc");
extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sThreadZeroed[] __asm__("s_09558bf4");
extern const char sRetryStatusError[] __asm__("s_09558c2c");
extern const char sRetryPrepareError[] __asm__("s_09558c7c");
extern const char sRetryCovered[] __asm__("s_09558ccc");
extern const char sRetryUnderrun[] __asm__("s_09558d0c");
extern const char sRetryUndefined[] __asm__("s_09558d4c");
extern const char sPlayStatusError[] __asm__("s_09558d90");
extern const char sPlayWriteError[] __asm__("s_09558dd4");
extern const char sPlayNothingWritten[] __asm__("s_09558e08");
extern const char sFlushFailed[] __asm__("s_09558e38");
extern const char sDrainFailed[] __asm__("s_09558e80");
extern const char sCleanUpStatusError[] __asm__("s_09558ec8");
extern const char sAlreadyFinished[] __asm__("s_09558f18");
extern const char sWatchdogChanged[] __asm__("s_09558f68");
extern const char sNoPlayData[] __asm__("s_09558fb0");
extern const char sUnexpectedExit[] __asm__("s_09558fec");

enum { SND_PCM_STATUS_NOTREADY, SND_PCM_STATUS_READY, SND_PCM_STATUS_PREPARED, SND_PCM_STATUS_RUNNING, SND_PCM_STATUS_UNDERRUN };
enum { PLAY_ABORTED = 3, PLAY_FINISHED = 4, PLAY_FAILED = 5 };

struct SPcmChannelStatus {
    int m_channel;
    int m_mode;
    int m_status;
    char m_pad12[172];

    int needsPrepare() const { return m_status == SND_PCM_STATUS_READY || m_status == SND_PCM_STATUS_UNDERRUN; }
};

void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
int hbWatchdogTimeout() __asm__("FUN_08084014");
int sndPcmChannelStatus(void *pcm, SPcmChannelStatus *status) __asm__("FUN_08049868");
int sndPcmPluginPrepare(void *pcm, int channel) __asm__("FUN_0804cdc8");
int sndPcmPlaybackFlush(void *pcm) __asm__("FUN_08049c3c");
int sndPcmPlaybackDrain(void *pcm) __asm__("FUN_08049050");
int sndPcmWrite(void *pcm, const void *data, int size) __asm__("FUN_0804c150");
const char *sndStrerror(int error) __asm__("FUN_0804c8dc");

void CHBGWavePlayer::abort()
{
    CHBTrace trace(&traceJob);
    m_flush = 1;
    m_abort = 1;
    if (noThread != m_threadId) {
        CWavePlayEvent event(4, m_threadId, m_instanceId);
        event.send();
        clearThreadId();
    } else {
        trace.warning(sThreadZeroed, m_instanceId);
    }
}

bool CHBGWavePlayer::isRetryPossible()
{
    bool possible = true;
    CHBTrace trace(&traceDevice);
    SPcmChannelStatus status;
    hbMemset(&status, 0, sizeof(status));
    status.m_channel = 0;
    if (sndPcmChannelStatus(m_pcm, &status) < 0) {
        trace.error(sRetryStatusError, m_instanceId);
        possible = false;
        hardwareFailed();
    } else if (status.needsPrepare()) {
        if (sndPcmPluginPrepare(m_pcm, 0) < 0) {
            trace.error(sRetryPrepareError, m_instanceId);
            possible = false;
            hardwareFailed();
        } else {
            trace.info(sRetryCovered, m_instanceId);
        }
    } else if (trace.isEnabled(8)) {
        switch (status.m_status) {
        case SND_PCM_STATUS_NOTREADY:
        case SND_PCM_STATUS_READY:
        case SND_PCM_STATUS_PREPARED:
        case SND_PCM_STATUS_RUNNING:
            break;
        case SND_PCM_STATUS_UNDERRUN:
            trace.info(sRetryUnderrun, m_instanceId);
            break;
        default:
            trace.error(sRetryUndefined, m_instanceId);
            break;
        }
    }
    return possible;
}

int CHBGWavePlayer::playRemainder()
{
    CHBTrace trace(&traceDevice);
    int left = m_fragmentSize * 2 - m_job.m_filled;
    hbMemset(m_buffer, 0, m_fragmentSize);
    while (left > 0) {
        int remainder = left % (unsigned)m_fragmentSize;
        int size = m_fragmentSize;
        if (remainder != 0)
            size = remainder;
        int written = sndPcmWrite(m_pcm, m_buffer, size);
        if (written < size) {
            if (!isRetryPossible()) {
                trace.error(sPlayStatusError, m_instanceId);
                return PLAY_FAILED;
            }
            if (written < 0)
                trace.error(sPlayWriteError, m_instanceId, sndStrerror(written));
            else if (written == 0)
                trace.warning(sPlayNothingWritten, m_instanceId);
        }
        left -= written;
    }
    return 0;
}

void CHBGWavePlayer::cleanUpPlayEnd()
{
    CHBTrace trace(&traceDevice);
    int result = 0;
    if (m_watchdog.m_enabled)
        result = playRemainder();
    if (result == 0) {
        if (!m_abort) {
            int error = sndPcmPlaybackFlush(m_pcm);
            if (error < 0)
                trace.warning(sFlushFailed, m_instanceId, sndStrerror(error));
        } else {
            m_abort = result;
            int error = sndPcmPlaybackDrain(m_pcm);
            if (error < 0)
                trace.warning(sDrainFailed, m_instanceId, sndStrerror(error));
        }
        if (!isRetryPossible()) {
            trace.error(sCleanUpStatusError, m_instanceId);
            hardwareFailed();
        } else if (noThread != m_threadId) {
            playFinished();
        } else {
            trace.warning(sAlreadyFinished, m_instanceId);
        }
    } else {
        hardwareFailed();
    }
}

void CHBGWavePlayer::play(const SWaveThreadId &threadId)
{
    CHBTrace trace(&traceJob);
    int timeout = hbWatchdogTimeout() >> 1;
    if (timeout != m_watchdog.m_timeout) {
        if (trace.isEnabled(64))
            trace.debug(sWatchdogChanged, m_instanceId, m_watchdog.m_timeout, timeout);
        m_watchdog.m_timeout = timeout;
    }
    m_threadId = threadId;
    if (m_open && isRetryPossible()) {
        CWaveSetUp setUp;
        getSetUp(setUp);
        bool failed = false;
        if (m_job.m_state == PLAY_INIT) {
            int loaded = loadSoundData(setUp.index());
            initJobData(setUp);
            if (!loaded) {
                trace.error(sNoPlayData, m_instanceId);
                m_index = -1;
                hardwareFailed();
                failed = true;
            }
        }
        if (!failed) {
            CWavePlayEvent event(m_job.m_previousState == PLAY_INIT ? 1 : 2, threadId, m_instanceId);
            event.send();
            m_deviceMutex.lock();
            switch (playLoop(setUp)) {
            case PLAY_ABORTED:
                playAborted();
                break;
            case PLAY_FINISHED:
                m_job.m_previousState = PLAY_INIT;
                m_job.m_state = PLAY_INIT;
                cleanUpPlayEnd();
                break;
            case PLAY_FAILED:
                m_job.m_previousState = PLAY_INIT;
                m_job.m_state = PLAY_INIT;
                hardwareFailed();
                break;
            default:
                trace.error(sUnexpectedExit, m_instanceId);
                break;
            }
            m_deviceMutex.unlock();
        }
    }
}
