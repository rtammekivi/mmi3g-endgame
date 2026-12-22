/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPDVDPlayerPresCtrl.h"

extern const CHBTraceInfo tracePlaybackState __asm__("d_09cf8c4c");
extern const CHBTraceInfo traceVideoInfo __asm__("d_09cf8c34");
extern const CHBTraceInfo tracePlayEvent __asm__("d_09cf8c04");
extern const char sIgnoringStopped[] __asm__("s_095f7814");
extern const char sNewPlaystate[] __asm__("s_095f787c");
extern const char sPlaystateIgnored[] __asm__("s_095f78a4");
extern const char sVideoInfo[] __asm__("s_095f7e04");
extern const char sPlayEvent[] __asm__("s_095f8260");

const char *playEventName(int event) __asm__("FUN_08f75694");

void CPDVDPlayerPresCtrl::onPlaybackState()
{
    CHBTrace trace(&tracePlaybackState);
    int state = playState();
    if (m_tracksessions->isTracksessionSet()) {
        if (m_model->m204() == 2 && state == 4 && m_model->playbackState() == 11) {
            trace.info(sIgnoringStopped);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sNewPlaystate, sessionStateName(state));
            m_model->vf7(state);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sPlaystateIgnored, state, sessionStateName(state));
    }
}

void CPDVDPlayerPresCtrl::onVideoInfo()
{
    CHBTrace trace(&traceVideoInfo);
    m_video.info = m_player->m_videoInfo;
    int system = m_video.info.m_system;
    int format = m_video.info.m_format;
    switch (system) {
    case 2:
        if (format == 2)
            m_video.standard = VIDEO_STANDARD_NTSC_WIDE;
        else
            m_video.standard = VIDEO_STANDARD_NTSC;
        break;
    case 1:
        if (format == 2)
            m_video.standard = VIDEO_STANDARD_PAL_WIDE;
        else
            m_video.standard = VIDEO_STANDARD_PAL;
        break;
    default:
        m_video.standard = VIDEO_STANDARD_NONE;
        break;
    }
    trace.info(sVideoInfo, system, format, m_video.info.m_width, m_video.info.m_height, m_video.standard);
    requestSetVideoFormat(m_model->videoFormat());
}

void CPDVDPlayerPresCtrl::onPlayEvent()
{
    CHBTrace trace(&tracePlayEvent);
    int event = m_player->m_playEvent;
    const long long &fid = m_player->m_playEventFid;
    if (trace.isEnabled(64))
        trace.debug(sPlayEvent, playEventName(event), fid);
    switch (event) {
    case 0:
        onFileChanged(fid);
        break;
    case 3:
        m_folderCache.queryFolder(m_model->m_folderPath, m_entryID, 0);
        break;
    }
}
