/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGWavePlayerStoppedC1EP19CGWavePlayerDevImpl=0x08550c4c _ZN19CGWavePlayerPlayingC1EP19CGWavePlayerDevImpl=0x0855000c _ZN18CGWavePlayerPausedC1EP19CGWavePlayerDevImpl=0x0854f128 _ZN19CGWavePlayerAbortedC1EP19CGWavePlayerDevImpl=0x0854ee64 _ZN23CGWavePlayerRequestPlayC1EP19CGWavePlayerDevImpl=0x085505a0 _ZN23CGWavePlayerRequestStopC1EP19CGWavePlayerDevImpl=0x0854f9ac _ZN24CGWavePlayerRequestAbortC1EP19CGWavePlayerDevImpl=0x0854f6cc _ZN24CGWavePlayerRequestPauseC1EP19CGWavePlayerDevImpl=0x0854f3ec _ZN29CGWavePlayerChannelsAvailableC1EP19CGWavePlayerDevImpl=0x0904edc0 _ZN32CGWavePlayerChannelsNotAvailableC1EP19CGWavePlayerDevImpl=0x0904ece0 _ZN22CGWavePlayerInitDeviceC1EP14CHBGWavePlayer=0x0904eb0c _ZN24CGWavePlayerDeInitDeviceC1EP14CHBGWavePlayer=0x0904ea20 _ZN21CGWavePlayerAllocatedC1EP19CGWavePlayerDevImplP17CGWavePlayerStateS3_S3_=0x0904e43c _ZN23CGWavePlayerDeallocatedC1EP19CGWavePlayerDevImplP17CGWavePlayerStateS3_S3_=0x0904e71c _ZN27CGWavePlayerRequestAllocateC1EP19CGWavePlayerDevImplP17CGWavePlayerStateS3_S3_=0x0904e574 _ZN29CGWavePlayerRequestDeallocateC1EP19CGWavePlayerDevImplP17CGWavePlayerStateS3_S3_=0x0904e648 */
#include "CGWavePlayerDeviceStates.h"
#include "CGWavePlayerPlayStates.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInit __asm__("d_09cdfe84");
extern const char sFile[] __asm__("s_095557e8");
extern const char sNoStopped[] __asm__("s_09556894");
extern const char sNoPlaying[] __asm__("s_095568e0");
extern const char sNoPaused[] __asm__("s_0955692c");
extern const char sNoAborted[] __asm__("s_09556978");
extern const char sNoRequestPlay[] __asm__("s_095569c4");
extern const char sNoRequestStop[] __asm__("s_09556a14");
extern const char sNoRequestAbort[] __asm__("s_09556a64");
extern const char sNoRequestPause[] __asm__("s_09556ab4");
extern const char sNoChannelsAvailable[] __asm__("s_09556734");
extern const char sNoChannelsNotAvailable[] __asm__("s_09556790");
extern const char sNoInitDevice[] __asm__("s_095567f0");
extern const char sNoDeInitDevice[] __asm__("s_09556840");
extern const char sNoAllocated[] __asm__("s_09556578");
extern const char sNoDeallocated[] __asm__("s_095565cc");
extern const char sNoRequestAllocate[] __asm__("s_09556620");
extern const char sNoRequestDeallocate[] __asm__("s_09556678");
extern const char sNoSubstates[] __asm__("s_095566d4");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

bool CGWavePlayerDevImpl::initPlayStates()
{
    bool done = true;
    CHBTrace trace(&traceInit);
    CGWavePlayerState *state = 0;
    state = new CGWavePlayerStopped(this);
    if (state) {
        m_states.insert(STATE_STOPPED, state);
    } else {
        hbAssertFailed(336, sFile);
        done = false;
        trace.error(sNoStopped, m_instanceId);
    }
    state = new CGWavePlayerPlaying(this);
    if (done == true && state) {
        m_states.insert(STATE_PLAYING, state);
    } else {
        hbAssertFailed(350, sFile);
        done = false;
        trace.error(sNoPlaying, m_instanceId);
    }
    state = new CGWavePlayerPaused(this);
    if (done == true && state) {
        m_states.insert(STATE_PAUSED, state);
    } else {
        hbAssertFailed(363, sFile);
        done = false;
        trace.error(sNoPaused, m_instanceId);
    }
    state = new CGWavePlayerAborted(this);
    if (done == true && state) {
        m_states.insert(STATE_ABORTED, state);
    } else {
        hbAssertFailed(376, sFile);
        done = false;
        trace.error(sNoAborted, m_instanceId);
    }
    state = new CGWavePlayerRequestPlay(this);
    if (done == true && state) {
        m_states.insert(STATE_REQUEST_PLAY, state);
    } else {
        hbAssertFailed(389, sFile);
        done = false;
        trace.error(sNoRequestPlay, m_instanceId);
    }
    state = new CGWavePlayerRequestStop(this);
    if (done == true && state) {
        m_states.insert(STATE_REQUEST_STOP, state);
    } else {
        hbAssertFailed(402, sFile);
        done = false;
        trace.error(sNoRequestStop, m_instanceId);
    }
    state = new CGWavePlayerRequestAbort(this);
    if (done == true && state) {
        m_states.insert(STATE_REQUEST_ABORT, state);
    } else {
        hbAssertFailed(415, sFile);
        done = false;
        trace.error(sNoRequestAbort, m_instanceId);
    }
    state = new CGWavePlayerRequestPause(this);
    if (done == true && state) {
        m_states.insert(STATE_REQUEST_PAUSE, state);
    } else {
        hbAssertFailed(428, sFile);
        done = false;
        trace.error(sNoRequestPause, m_instanceId);
    }
    return done;
}

bool CGWavePlayerDevImpl::initHWStates()
{
    bool done = true;
    CHBTrace trace(&traceInit);
    CGWavePlayerState *state = 0;
    state = new CGWavePlayerInitDevice(m_player);
    if (state) {
        m_states.insert(STATE_INIT_DEVICE, state);
    } else {
        hbAssertFailed(453, sFile);
        done = false;
        trace.error(sNoInitDevice, m_instanceId);
    }
    state = new CGWavePlayerDeInitDevice(m_player);
    if (done == true && state) {
        m_states.insert(STATE_DEINIT_DEVICE, state);
    } else {
        hbAssertFailed(466, sFile);
        done = false;
        trace.error(sNoDeInitDevice, m_instanceId);
    }
    return done;
}

bool CGWavePlayerDevImpl::initMOSTChStates()
{
    bool done = true;
    CHBTrace trace(&traceInit);
    CGWavePlayerState *state = 0;
    state = new CGWavePlayerChannelsAvailable(this);
    if (state) {
        m_states.insert(STATE_ALLOCATE_CHANNELS, state);
    } else {
        hbAssertFailed(491, sFile);
        done = false;
        trace.error(sNoChannelsAvailable, m_instanceId);
    }
    state = new CGWavePlayerChannelsNotAvailable(this);
    if (done == true && state) {
        m_states.insert(STATE_DEALLOCATE_CHANNELS, state);
    } else {
        hbAssertFailed(504, sFile);
        done = false;
        trace.error(sNoChannelsNotAvailable, m_instanceId);
    }
    return done;
}

static inline int anyMissing(int first, int second)
{
    return first == -1 || second == -1;
}

bool CGWavePlayerDevImpl::initAllocateStates()
{
    bool done = true;
    CHBTrace trace(&traceInit);
    int deInitIndex = m_states.find(STATE_DEINIT_DEVICE);
    int channelsIndex = m_states.find(STATE_DEALLOCATE_CHANNELS);
    int stoppedIndex = m_states.find(STATE_STOPPED);
    if (!anyMissing(deInitIndex, channelsIndex) && stoppedIndex != -1) {
        CGWavePlayerState *deInitDevice = getState(STATE_DEINIT_DEVICE);
        CGWavePlayerState *channelsNotAvailable = getState(STATE_DEALLOCATE_CHANNELS);
        CGWavePlayerState *stopped = getState(STATE_STOPPED);
        CGWavePlayerState *state = 0;
        state = new CGWavePlayerAllocated(this, deInitDevice, channelsNotAvailable, stopped);
        if (state) {
            m_states.insert(STATE_ALLOCATED, state);
        } else {
            hbAssertFailed(547, sFile);
            done = false;
            trace.error(sNoAllocated, m_instanceId);
        }
        state = new CGWavePlayerDeallocated(this, deInitDevice, channelsNotAvailable, stopped);
        if (done == true && state) {
            m_states.insert(STATE_DEALLOCATED, state);
        } else {
            hbAssertFailed(559, sFile);
            done = false;
            trace.error(sNoDeallocated, m_instanceId);
        }
        state = new CGWavePlayerRequestAllocate(this, deInitDevice, channelsNotAvailable, stopped);
        if (done == true && state) {
            m_states.insert(STATE_REQUEST_ALLOCATE, state);
        } else {
            hbAssertFailed(571, sFile);
            done = false;
            trace.error(sNoRequestAllocate, m_instanceId);
        }
        state = new CGWavePlayerRequestDeallocate(this, deInitDevice, channelsNotAvailable, stopped);
        if (done != true || !state) {
            hbAssertFailed(583, sFile);
            done = false;
            trace.error(sNoRequestDeallocate, m_instanceId);
        } else {
            m_states.insert(STATE_REQUEST_DEALLOCATE, state);
        }
    } else {
        hbAssertFailed(535, sFile);
        done = false;
        trace.error(sNoSubstates, m_instanceId);
    }
    return done;
}
