/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo traceRequestPlay __asm__("d_09cf99d8");
extern const CHBTraceInfo traceRequestResume __asm__("d_09cf99cc");
extern const CHBTraceInfo traceRequestPause __asm__("d_09cf99c0");
extern const CHBTraceInfo traceRequestStop __asm__("d_09cf99b4");
extern const CHBTraceInfo traceRequestSeek __asm__("d_09cf99a8");
extern const char msgRequestPlay[] __asm__("s_09608510");
extern const char msgRequestResume[] __asm__("s_09608544");
extern const char msgRequestPause[] __asm__("s_09608578");
extern const char msgRequestStop[] __asm__("s_096085ac");
extern const char msgRequestSeek[] __asm__("s_096085e0");

void C_095fb50c_0::vf2_095fb50c_0()
{
}

void C_095fb50c_0::setActive(int active)
{
    if (m_active != active) {
        if (!m_initialized) {
            m_initialized = 1;
            initialize();
        }
        m_active = active;
        if (active)
            activate();
        else
            deactivate();
    }
}

void C_095fb50c_0::requestPlay()
{
    CHBTrace trace(&traceRequestPlay);
    if (trace.isEnabled(64))
        trace.debug(msgRequestPlay, sessionStateName(m_model->playbackState()));
    m_tracksessions->play();
}

void C_095fb50c_0::requestResume()
{
    CHBTrace trace(&traceRequestResume);
    if (trace.isEnabled(64))
        trace.debug(msgRequestResume, sessionStateName(m_model->playbackState()));
    m_tracksessions->resume();
}

void C_095fb50c_0::requestPause()
{
    CHBTrace trace(&traceRequestPause);
    if (trace.isEnabled(64))
        trace.debug(msgRequestPause, sessionStateName(m_model->playbackState()));
    m_tracksessions->pause();
}

void C_095fb50c_0::requestStop()
{
    CHBTrace trace(&traceRequestStop);
    if (trace.isEnabled(64))
        trace.debug(msgRequestStop, sessionStateName(m_model->playbackState()));
    m_tracksessions->stop();
}

int C_095fb50c_0::requestSeek(const int &direction, const int &rate)
{
    unsigned interval = 1;
    CHBTrace trace(&traceRequestSeek);
    trace.info(msgRequestSeek, direction, rate);
    int dir = 0;
    switch (direction) {
    case 0:
        dir = 0;
        break;
    case 1:
        dir = 1;
        break;
    }
    switch (rate) {
    case -1:
        interval = 1000;
        break;
    case 1:
        interval = 2000;
        break;
    case 2:
        interval = 4000;
        break;
    case 3:
        interval = 6000;
        break;
    case 4:
        interval = 8000;
        break;
    case 5:
        interval = 12000;
        break;
    case 6:
        interval = 16000;
        break;
    case 7:
        interval = 32000;
        break;
    case 8:
        interval = 500;
        break;
    case 9:
        interval = 250;
        break;
    case 10:
        interval = 167;
        break;
    case 11:
        interval = 125;
        break;
    case 12:
        interval = 83;
        break;
    case 13:
        interval = 63;
        break;
    case 14:
        interval = 31;
        break;
    default:
        interval = 1000;
        break;
    }
    if (interval > 999)
        m_player->fastPlay(dir, interval);
    else
        m_player->slowPlay(dir, interval);
    return interval;
}

extern const CHBTraceInfo traceSetFileName __asm__("d_09cf999c");
extern const char extensionDot[] __asm__("d_0960861e + 2");
extern const char msgFileName[] __asm__("s_09608624");
extern const char msgVideoCodec[] __asm__("s_09608640");
extern const char codecCda[] __asm__("d_09608650");
extern const char codecCdda[] __asm__("s_09608654");
extern const char msgAudioCodec[] __asm__("s_0960865c");

void hmiSetMediaInfo(const char *codec, int bitrate, int sampleRate, int a, const char *format, int audio, int b,
                     int c) __asm__("FUN_090283a8");
void playerSetFileName(const CHBString &name, CPMMEPlayer *player) __asm__("FUN_087ad950");

void playerSetFileName(const CHBString &name, CPMMEPlayer *player)
{
    CHBTrace trace(&traceSetFileName);
    const CVideoInfo *video;
    int videoState;
    const CAudioInfo *audio;
    int audioState;
    videoState = player->m_videoState;
    video = &player->m_videoInfo;
    audioState = player->m_audioState;
    audio = &player->m_audioInfo;
    CHBString format;
    int bitrate = 0;
    if (!name.isEmpty()) {
        CHBStringIterator it = name.findLast(CHBString(extensionDot));
        it++;
        format = name.mid(it);
        if (trace.isEnabled(64))
            trace.debug(msgFileName, name.c_str(), format.c_str());
    }
    const char *codec;
    if (videoState == 2) {
        codec = video->m_name.c_str();
        trace.info(msgVideoCodec, codec);
        hmiSetMediaInfo(codec, 0, 0, 0, format.c_str(), 0, 0, 0);
    }
    if (audioState == 2) {
        int sampleRate = audio->m_sampleRate;
        codec = audio->m_name.c_str();
        unsigned rate = audio->m_bitrate;
        if (rate) {
            bitrate = (rate << 10) / 1000;
            if (bitrate % 128)
                bitrate++;
            bitrate *= 1000;
        }
        int cdda = 0;
        {
            CHBString cda(codecCda);
            if (format == cda && !*codec)
                cdda = 1;
        }
        if (cdda)
            codec = codecCdda;
        trace.info(msgAudioCodec, codec, bitrate, sampleRate);
        hmiSetMediaInfo(codec, bitrate, sampleRate, 0, format.c_str(), 1, 0, 0);
    }
}

int sessionStateFromPlayState(int state) __asm__("FUN_087adb58");

int sessionStateFromPlayState(int state)
{
    switch (state) {
    case 0: return 3;
    case 1: return 5;
    case 2: return 4;
    case 3: return 8;
    case 4: return 9;
    case 5: return 6;
    case 6: return 7;
    default: return 0;
    }
}
