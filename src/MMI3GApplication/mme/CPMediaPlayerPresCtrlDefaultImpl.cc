/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CLastModeD1Ev=0x08798dc4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN13CPlayPositionC1ERKS_=0x09182560 _ZN13CPlayPositionD1Ev=0x09182574 _ZN7CHBListI13CPlaybackModeEixEi=0x0878541c _ZN12CVideoLayoutC1Ev=0x08f76090 _ZN13CPlayPositionC1Ev=0x09182524 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 sprintf=0x0804bf58 */
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

enum { SLOT_TYPE_DISC = 0, SLOT_TYPE_HDD = 2, SLOT_TYPE_IPOD = 3 };
enum { DEVICE_TYPE_CD = 3 };
enum { MEDIA_TYPE_AUDIO = 1, MEDIA_TYPE_DVD_VIDEO = 2, MEDIA_TYPE_DVD_AUDIO = 3 };
enum { STATE_ACTIVATING = 2 };

extern const CHBTraceInfo traceRequestSetActiveMedia __asm__("d_09cf90f4");
extern const char msgModeDiffers[] __asm__("s_095fc394");
extern const char msgSwitchIPod[] __asm__("s_095fc3dc");
extern const char msgSwitchCDDA[] __asm__("s_095fc454");
extern const char msgSwitchDVD[] __asm__("s_095fc488");
extern const char msgSwitchFolder[] __asm__("s_095fc4bc");
extern const char msgSwitchDBL[] __asm__("s_095fc4f4");
extern const char msgSwitchDefault[] __asm__("s_095fc528");
extern const char msgNoCtrl[] __asm__("s_095fc560");
extern const char emptyName[] __asm__("s_095fb5d0");

void CPMediaPlayerPresCtrlDefaultImpl::requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode,
                                                             int autoPlay)
{
    CHBTrace trace(&traceRequestSetActiveMedia);
    int play = autoPlay;
    CLastMode mode(lastMode);
    if (mode.m_dbl != m_browseMode || mode.m_48 != m_contentFilter) {
        trace.info(msgModeDiffers);
        mode.makeEmpty(medium, medium.m_fullId, medium.m_name);
        mode.m_dbl = m_browseMode;
        mode.m_48 = m_contentFilter;
    }
    m_model->vf4(mode.m_dbl);
    m_model->vf5(mode.m_48);

    CPMediaSubCtrl *ctrl = m_activeCtrl;
    switch (medium.m_slotType) {
    case SLOT_TYPE_IPOD:
        trace.error(msgSwitchIPod);
        break;
    case SLOT_TYPE_DISC:
    case SLOT_TYPE_HDD:
        if (!mode.m_dbl) {
            int mediaType = medium.m_mediaType;
            if ((medium.m_deviceType == DEVICE_TYPE_CD) & (mediaType == MEDIA_TYPE_AUDIO)) {
                trace.info(msgSwitchCDDA);
                ctrl = &m_cddaCtrl;
                play = 0;
            } else if ((unsigned)(mediaType - MEDIA_TYPE_DVD_VIDEO) <= 1) {
                trace.info(msgSwitchDVD);
                play = 0;
            } else {
                trace.info(msgSwitchFolder);
                ctrl = &m_folderCtrl;
            }
        } else {
            trace.info(msgSwitchDBL);
            ctrl = &m_dblCtrl;
        }
        break;
    default:
        trace.info(msgSwitchDefault);
        ctrl = &m_defaultCtrl;
        break;
    }

    if (((ctrl != m_activeCtrl) & (ctrl != 0)) != 0) {
        if (m_activeCtrl)
            m_activeCtrl->setActive(0);
        ctrl->setActive(1);
        m_activeCtrl = ctrl;
    }

    if (m_activeCtrl) {
        m_state = STATE_ACTIVATING;
        m_stamp = m_model->playPosition().m_id;
        m_entryID = mode.m_24;
        m_timePos = mode.m_16;
        m_position = mode.m_position;
        m_10c8 = emptyName;
        m_10d4 = 0;
        m_lastMedium = medium;
        if (mode.m_noPosition)
            m_tracksessions->mapTracksession(medium.m_id, mode.m_position, CHBString(emptyName));
        m_tracksessions->changeActiveMedia(medium.m_id, mode.m_noPosition ? 0 : mode.m_position, CHBString(emptyName));
        m_activeCtrl->setActiveMedia(mode, play);
    } else {
        trace.error(msgNoCtrl);
    }
}

extern const CHBTraceInfo traceRequestSetEntry __asm__("d_09cf90e8");
extern const CHBTraceInfo traceRequestSetBrowseMode __asm__("d_09cf9040");
extern const CHBTraceInfo traceRequestEnableContentFilter __asm__("d_09cf8ff8");
extern const CHBTraceInfo traceRequestChangeFolder __asm__("d_09cf9028");
extern const CHBTraceInfo traceRequestList __asm__("d_09cf8fec");
extern const CHBTraceInfo traceRequestExecuteMenuCmd __asm__("d_09cf90ac");
extern const CHBTraceInfo traceRequestSetRating __asm__("d_09cf907c");
extern const CHBTraceInfo traceRequestDetailInfo __asm__("d_09cf904c");
extern const CHBTraceInfo traceRequestStillSkip __asm__("d_09cf9058");
extern const CHBTraceInfo traceRequestSetMenuLanguage __asm__("d_09cf9070");
extern const char msgSetEntry[] __asm__("s_095fb5d4");
extern const char msgSetEntryUnsupported[] __asm__("s_095fb624");
extern const char msgSetEntryNoCtrl[] __asm__("s_095fb694");
extern const char msgSetBrowseMode[] __asm__("s_095fb944");
extern const char strEnable[] __asm__("s_095fb980");
extern const char strDisable[] __asm__("s_095fb988");
extern const char msgEnableContentFilter[] __asm__("s_095fb990");
extern const char msgChangeFolder[] __asm__("s_095fb9d4");
extern const char msgChangeFolderNoCtrl[] __asm__("s_095fba0c");
extern const char msgList[] __asm__("s_095fba54");
extern const char msgListNoCtrl[] __asm__("s_095fba84");
extern const char msgExecuteMenuCmd[] __asm__("s_095fbac4");
extern const char msgSetRating[] __asm__("s_095fbcc8");
extern const char msgSetRatingNoCtrl[] __asm__("s_095fbd10");
extern const char msgDetailInfo[] __asm__("s_095fbd54");
extern const char msgDetailInfoNoCtrl[] __asm__("s_095fbd9c");
extern const char msgStillSkip[] __asm__("s_095fbde0");
extern const char msgStillSkipUnsupported[] __asm__("s_095fbe18");
extern const char msgLanguage[] __asm__("s_095fbe44");
extern const char msgInvalidLanguage[] __asm__("s_095fbe54");

void modelClearFlag(CPMediaPlayerModel *model, unsigned flag) __asm__("FUN_091832a8");

static inline int isDvd(int mediaType)
{
    int dvd = 0;
    if (mediaType == MEDIA_TYPE_DVD_VIDEO || mediaType == MEDIA_TYPE_DVD_AUDIO)
        dvd = 1;
    return dvd;
}

void CPMediaPlayerPresCtrlDefaultImpl::activate()
{
    m_browseMode = m_model->browseMode();
    m_contentFilter = m_model->contentFilter();
    if (m_activeCtrl)
        m_activeCtrl->setActive(1);
}

void CPMediaPlayerPresCtrlDefaultImpl::deactivate()
{
    m_playmodePending = 0;
    if (m_activeCtrl)
        m_activeCtrl->setActive(0);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetEntry(const unsigned long long &entryID, const int &timePos)
{
    CHBTrace trace(&traceRequestSetEntry);
    trace.info(msgSetEntry, entryID, timePos);
    int dvd = isDvd(m_lastMedium.m_mediaType);
    if (m_activeCtrl) {
        if (!dvd) {
            m_model->vf7(2);
            CPlayPosition stamp(m_model->playPosition());
            m_state = 1;
            m_stamp = stamp.m_id;
            m_entryID = entryID;
            m_timePos = timePos;
            m_10c8 = emptyName;
            CPMediaSubCtrl *ctrl = m_activeCtrl;
            m_position = 0;
            ctrl->requestSetEntry(entryID);
        } else {
            trace.error(msgSetEntryUnsupported);
        }
    } else {
        trace.error(msgSetEntryNoCtrl);
    }
}

extern const CHBTraceInfo traceRequestSkip __asm__("d_09cf90d0");
extern const char strButtons[] __asm__("s_095fb6d8");
extern const char strPlayback[] __asm__("s_095fb6e0");
extern const char msgRequestSkip[] __asm__("s_095fb6ec");
extern const char msgSkipPlayback[] __asm__("s_095fb730");
extern const char msgSkipFolderNext[] __asm__("s_095fb760");
extern const char msgSkipNextInvalid[] __asm__("s_095fb784");
extern const char msgSkipFolderPrev[] __asm__("s_095fb7d0");
extern const char msgSkipPrevInvalid[] __asm__("s_095fb7f4");
extern const char msgSkipBeginIPod[] __asm__("s_095fb840");
extern const char msgSkipNextFolderNoCtrl[] __asm__("s_095fb898");
extern const char msgSkipPrevFolderNoCtrl[] __asm__("s_095fb8b8");
extern const char msgUnknownSkipMode[] __asm__("s_095fb8d8");
extern const char msgSkipDvd[] __asm__("s_095fb8ec");
extern const char msgDvdUnknownSkipMode[] __asm__("s_095fb918");

const char *skipModeName(const int &mode) __asm__("FUN_0879e4ac");

void CPMediaPlayerPresCtrlDefaultImpl::requestSkip(const int &mode)
{
    int buttons = 0;
    CHBTrace trace(&traceRequestSkip);
    switch (m_lastMedium.m_deviceType) {
    case 1:
    case 2:
        buttons = 1;
        break;
    case 3:
        if (isDvd(m_lastMedium.m_mediaType))
            buttons = 1;
        break;
    default:
        buttons = 0;
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(msgRequestSkip, mode, skipModeName(mode), buttons ? strButtons : strPlayback);
    if (!buttons && m_lastMedium.m_deviceType == 9 && (mode == 0 || mode == 1)) {
        m_timePos = 0;
        m_player->skip(mode, 0);
        return;
    }
    if (!buttons) {
        trace.info(msgSkipPlayback);
        const CPlayerTrackPosition &position = m_player->m_trackPosition;
        int random = m_player->random();
        m_timePos = 0;
        switch (mode) {
        case 0:
            if (m_player->m_118 == 2 && m_player->m_120 == 2) {
                int skip = position.m_count != position.m_index || random != 0;
                if (skip) {
                    m_player->skip(0, 0);
                } else if (m_activeCtrl) {
                    trace.info(msgSkipFolderNext);
                    m_activeCtrl->skipFolder(m_model->m_folderPath, m_model->playPosition(), 0);
                }
            } else {
                trace.warning(msgSkipNextInvalid);
                m_player->skip(0, 0);
            }
            break;
        case 1:
            if (m_player->m_118 == 2 && m_player->m_120 == 2) {
                int skip = position.m_index != 1 || random != 0;
                if (skip) {
                    m_player->skip(1, 0);
                } else if (m_activeCtrl) {
                    trace.info(msgSkipFolderPrev);
                    m_activeCtrl->skipFolder(m_model->m_folderPath, m_model->playPosition(), 1);
                }
            } else {
                trace.warning(msgSkipPrevInvalid);
                m_player->skip(1, 0);
            }
            break;
        case 2:
            if (m_lastMedium.m_deviceType == 1) {
                trace.warning(msgSkipBeginIPod);
            } else {
                long long track = m_position1098.m_id;
                int position = 0;
                m_player->changeTrack(&track, &position, 1);
            }
            break;
        case 3:
            if (m_activeCtrl)
                m_activeCtrl->skipFolder(m_model->m_folderPath, m_model->playPosition(), 0);
            else
                trace.error(msgSkipNextFolderNoCtrl);
            break;
        case 4:
            if (m_activeCtrl)
                m_activeCtrl->skipFolder(m_model->m_folderPath, m_model->playPosition(), 1);
            else
                trace.error(msgSkipPrevFolderNoCtrl);
            break;
        default:
            trace.warning(msgUnknownSkipMode);
            break;
        }
    } else {
        trace.info(msgSkipDvd);
        switch (mode) {
        case 0:
            m_dvd->sendKey(15);
            break;
        case 1:
            m_dvd->sendKey(16);
            break;
        case 2:
            m_dvd->sendKey(16);
            break;
        case 3:
            if (m_activeCtrl)
                m_activeCtrl->skipFolder(m_model->m_folderPath, m_position1098, 0);
            else
                trace.error(msgSkipNextFolderNoCtrl);
            break;
        case 4:
            if (m_activeCtrl)
                m_activeCtrl->skipFolder(m_model->m_folderPath, m_position1098, 1);
            else
                trace.error(msgSkipPrevFolderNoCtrl);
            break;
        default:
            trace.warning(msgDvdUnknownSkipMode);
            break;
        }
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetBrowseMode(const int &mode)
{
    CHBTrace trace(&traceRequestSetBrowseMode);
    trace.info(msgSetBrowseMode, mode);
    m_browseMode = mode;
}

void CPMediaPlayerPresCtrlDefaultImpl::requestEnableContentFilter(const int &enable)
{
    CHBTrace trace(&traceRequestEnableContentFilter);
    trace.info(msgEnableContentFilter, enable ? strEnable : strDisable);
    m_contentFilter = enable;
}

void CPMediaPlayerPresCtrlDefaultImpl::requestChangeFolder(const void *folder)
{
    CHBTrace trace(&traceRequestChangeFolder);
    trace.info(msgChangeFolder);
    if (m_activeCtrl) {
        modelClearFlag(m_model, 0xc0000009);
        modelClearFlag(m_model, 0xc0000005);
        m_activeCtrl->requestChangeFolder(folder);
    } else {
        trace.error(msgChangeFolderNoCtrl);
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::requestList(int a, int b, int c, int d)
{
    CHBTrace trace(&traceRequestList);
    trace.info(msgList);
    if (m_activeCtrl)
        m_activeCtrl->requestPlaylist(a, b, c, d);
    else
        trace.error(msgListNoCtrl);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestExecuteMenuCmd(const int &cmd)
{
    CHBTrace trace(&traceRequestExecuteMenuCmd);
    trace.error(msgExecuteMenuCmd, cmd);
}

extern const CHBTraceInfo traceRequestSetVideoFormat __asm__("d_09cf90b8");
extern const char msgIllegalVideoStandard[] __asm__("s_095fbb30");
extern const char msgVideoFormatMode[] __asm__("s_095fbb88");
extern const char msgVideoFormatSource[] __asm__("s_095fbbcc");
extern const char msgVideoFormatDest[] __asm__("s_095fbc20");
extern const char msgVideoFormatFrame[] __asm__("s_095fbc74");

void CPMediaPlayerPresCtrlDefaultImpl::requestSetVideoFormat(const int &format)
{
    CHBTrace trace(&traceRequestSetVideoFormat);
    int mode = 5;
    CVideoLayout layout;
    layout.m_srcTop = 0;
    layout.m_srcBottom = 575;
    layout.m_srcLeft = 0;
    layout.m_srcRight = 719;
    layout.m_dstTop = 0;
    layout.m_dstBottom = 479;
    layout.m_dstLeft = 0;
    layout.m_dstRight = 799;
    layout.m_width = 800;
    layout.m_height = 480;
    switch (m_videoStandard) {
    case 1:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 2:
            layout.m_srcTop = 72;
            layout.m_srcBottom = 503;
            break;
        case 3:
            layout.m_srcTop = 41;
            layout.m_srcBottom = 534;
            break;
        case 4:
            layout.m_srcTop = 125;
            layout.m_srcBottom = 450;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 2:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 2:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 3:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 4:
            layout.m_srcTop = 70;
            layout.m_srcBottom = 505;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 3:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 2:
            layout.m_srcTop = 60;
            layout.m_srcBottom = 419;
            break;
        case 3:
            layout.m_srcTop = 34;
            layout.m_srcBottom = 445;
            break;
        case 4:
            layout.m_srcTop = 104;
            layout.m_srcBottom = 375;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 4:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 2:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 3:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 4:
            layout.m_srcTop = 58;
            layout.m_srcBottom = 421;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 0: {
        unsigned short height = 0;
        unsigned short width = 0;
        switch (format) {
        case 1:
        {
            unsigned x = m_videoInfo.m_width * 3 / 4;
            if (x > m_videoInfo.m_height)
                x = m_videoInfo.m_height;
            height = x;
            x = m_videoInfo.m_height * 4 / 3;
            if (x > m_videoInfo.m_width)
                x = m_videoInfo.m_width;
            width = x;
        }
            break;
        case 2:
        {
            unsigned x = m_videoInfo.m_width * 9 / 16;
            if (x > m_videoInfo.m_height)
                x = m_videoInfo.m_height;
            height = x;
            x = m_videoInfo.m_height * 16 / 9;
            if (x > m_videoInfo.m_width)
                x = m_videoInfo.m_width;
            width = x;
        }
            break;
        case 3:
        {
            unsigned x = m_videoInfo.m_width * 9 / 15;
            if (x > m_videoInfo.m_height)
                x = m_videoInfo.m_height;
            height = x;
            x = m_videoInfo.m_height * 15 / 9;
            if (x > m_videoInfo.m_width)
                x = m_videoInfo.m_width;
            width = x;
        }
            break;
        case 4:
        {
            unsigned x = m_videoInfo.m_width * 20 / 47;
            if (x > m_videoInfo.m_height)
                x = m_videoInfo.m_height;
            height = x;
            x = m_videoInfo.m_height * 47 / 20;
            if (x > m_videoInfo.m_width)
                x = m_videoInfo.m_width;
            width = x;
        }
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        unsigned short top = (m_videoInfo.m_height - height) / 2;
        unsigned short left = (m_videoInfo.m_width - width) / 2;
        layout.m_srcTop = top;
        layout.m_srcBottom = m_videoInfo.m_height - top - 1;
        layout.m_srcLeft = left;
        layout.m_srcRight = m_videoInfo.m_width - left - 1;
        break;
    }
    default:
        trace.error(msgIllegalVideoStandard);
        break;
    }
    switch (format) {
    case 1:
        layout.m_dstTop = 0;
        layout.m_dstBottom = 479;
        layout.m_dstLeft = 80;
        layout.m_dstRight = 720;
        break;
    case 2:
        layout.m_dstTop = 15;
        layout.m_dstBottom = 465;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 3:
        layout.m_dstTop = 0;
        layout.m_dstBottom = 479;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 4:
        layout.m_dstTop = 70;
        layout.m_dstBottom = 410;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 0:
    case 5:
        mode = 4;
        break;
    }
    trace.info(msgVideoFormatMode, mode);
    trace.info(msgVideoFormatSource, layout.m_srcLeft, layout.m_srcRight, layout.m_srcTop, layout.m_srcBottom);
    trace.info(msgVideoFormatDest, layout.m_dstLeft, layout.m_dstRight, layout.m_dstTop, layout.m_dstBottom);
    trace.info(msgVideoFormatFrame, layout.m_width, layout.m_height);
    m_player->setVideoFormat(mode, layout);
    m_model->setVideoFormat(format);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetRating(const long long &entryID, const unsigned &rating)
{
    CHBTrace trace(&traceRequestSetRating);
    if (m_activeCtrl) {
        trace.info(msgSetRating, rating, entryID);
        m_activeCtrl->requestSetRating(entryID, rating);
    } else {
        trace.error(msgSetRatingNoCtrl);
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::requestDetailInfo(const long long &entryID)
{
    CHBTrace trace(&traceRequestDetailInfo);
    trace.info(msgDetailInfo, entryID);
    if (m_activeCtrl)
        m_activeCtrl->requestTrackInfo(entryID);
    else
        trace.error(msgDetailInfoNoCtrl);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestStillSkip(const int &direction)
{
    CHBTrace trace(&traceRequestStillSkip);
    trace.info(msgStillSkip, direction);
    trace.warning(msgStillSkipUnsupported);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetMenuLanguage(const CHBString &language)
{
    CHBTrace trace(&traceRequestSetMenuLanguage);
    const char *text = language.c_str();
    trace.info(msgLanguage, text);
    if ((unsigned)(language.size() + 1) > 1)
        m_dvd->setMenuLanguage(CDvdLanguage(text[0], text[1]));
    else
        trace.warning(msgInvalidLanguage, text);
}

extern const CHBTraceInfo traceRequestFullyQualifiedName __asm__("d_09cf9064");
extern const CHBTraceInfo traceRequestSetAudioStream __asm__("d_09cf8fe0");
extern const CHBTraceInfo traceRequestSetSubtitle __asm__("d_09cf9034");
extern const CHBTraceInfo traceSetPlaybackMode __asm__("d_09cf90c4");
extern const CHBTraceInfo traceResetPlaybackMode __asm__("d_09cf8fc8");
extern const CHBTraceInfo traceFillLastMode __asm__("d_09cf8fbc");
extern const char msgFullyQualifiedName[] __asm__("s_095fbe80");
extern const char msgFullyQualifiedNameNoCtrl[] __asm__("s_095fbec0");
extern const char msgSelectAudioStream[] __asm__("s_095fbf0c");
extern const char msgAudioStreamRange[] __asm__("s_095fbf30");
extern const char msgSubtitle[] __asm__("s_095fbf54");
extern const char msgRandomOn[] __asm__("s_095fbf9c");
extern const char msgRandomOff[] __asm__("s_095fbfc8");
extern const char msgRepeatOn[] __asm__("s_095fbff4");
extern const char msgRepeatOff[] __asm__("s_095fc02c");
extern const char msgResetPlaybackMode[] __asm__("s_095fc32c");

void CPMediaPlayerPresCtrlDefaultImpl::requestFullyQualifiedName(const void *entry)
{
    CHBTrace trace(&traceRequestFullyQualifiedName);
    trace.info(msgFullyQualifiedName);
    if (m_activeCtrl)
        m_activeCtrl->requestFullyQualifiedName(entry);
    else
        trace.error(msgFullyQualifiedNameNoCtrl);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetAudioStream(const int &index)
{
    CHBTrace trace(&traceRequestSetAudioStream);
    if (index < m_model->m_audioStreamCount) {
        trace.info(msgSelectAudioStream, index);
        m_dvd->setAudioStream(index + 1);
        m_model->setAudioStream(index);
    } else {
        trace.warning(msgAudioStreamRange, index);
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetSubtitle(const int &index)
{
    CHBTrace trace(&traceRequestSetSubtitle);
    trace.info(msgSubtitle, index);
    if (index < m_model->m_subtitleCount)
        m_dvd->setSubtitle(index);
    m_model->setSubtitle(index);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetLanguage(const int &kind)
{
    m_dvd->setLanguage(kind, CDvdLanguage(0, 0));
}

void CPMediaPlayerPresCtrlDefaultImpl::setPlaybackMode(const CPlaybackMode &mode)
{
    CHBTrace trace(&traceSetPlaybackMode);
    if (mode.m_random == 2) {
        trace.info(msgRandomOn);
        m_player->setRandom(1);
    } else {
        trace.info(msgRandomOff);
        m_player->setRandom(0);
    }
    if (mode.m_repeat == 1) {
        trace.info(msgRepeatOn);
        m_player->setRepeat(2);
    } else {
        trace.info(msgRepeatOff);
        m_player->setRepeat(1);
    }
}

extern const CHBTraceInfo traceOnPositionUpdate __asm__("d_09cf9088");
extern const char msgPositionInvalidating[] __asm__("s_095fc128");
extern const char msgPositionFid[] __asm__("s_095fc164");
extern const char strValid[] __asm__("s_095fc1c0");
extern const char strInvalid[] __asm__("s_095fc1c8");
extern const char msgPositionRequestPath[] __asm__("s_095fc1d0");
extern const char strTrksessionSet[] __asm__("s_095fc234");
extern const char strNoTrksession[] __asm__("s_095fc244");
extern const char msgPositionIgnored[] __asm__("s_095fc254");
extern const char msgPlayPositionInvalid[] __asm__("s_095fc2b8");
extern const char msgPositionUnknownEvent[] __asm__("s_095fc2e8");

void CPMediaPlayerPresCtrlDefaultImpl::onPositionUpdate(const CMmePlaybackUpdate &update)
{
    if (!isActive())
        return;
    int zero = 0;
    CHBTrace trace(&traceOnPositionUpdate);
    if (update.m_id == 0xc0000000) {
        if (m_player->m_118 == 2) {
            const CPlayerTrackPosition &position = m_player->m_trackPosition;
            m_position1098.m_id = position.m_fid;
            m_position1098.m_time = position.m_time / 1000 * 1000;
            if (isStream(m_activeCtrl)) {
                m_model->setPlayPosition(CPlayPosition(m_position1098));
                return;
            }
            if (m_tracksessions->isTracksessionSet() && m_state != 0) {
                if (m_position1098.m_id == m_entryID || m_position1098.m_id != m_stamp) {
                    trace.info(msgPositionInvalidating);
                    m_state = zero;
                    m_stamp = 0;
                    m_entryID = 0;
                    m_position = 0;
                    m_timePos = zero;
                }
            }
            if (m_state == 0) {
                if ((m_model->playPosition().m_id == m_position1098.m_id && m_model->m_20c == 2) || !m_activeCtrl) {
                    if (trace.isEnabled(8))
                        trace.info(msgPositionFid, m_position1098.m_id, m_position1098.m_time, position.m_index, position.m_count);
                    setPlayPosition(CPlayPosition(m_position1098));
                } else {
                    if (trace.isEnabled(64)) {
                        const char *folder = m_model->m_20c == 2 ? strValid : strInvalid;
                        trace.debug(msgPositionRequestPath, m_position1098.m_id, m_position1098.m_time, folder);
                    }
                    m_activeCtrl->restartAt(m_position1098.m_id);
                    m_10d8 = 1;
                }
                if (m_10d8) {
                    m_10d8 = 0;
                    if (position.m_count <= position.m_index)
                        m_activeCtrl->vf17_095ffc00();
                }
            } else if (trace.isEnabled(64)) {
                trace.debug(msgPositionIgnored, m_tracksessions->isTracksessionSet() ? strTrksessionSet : strNoTrksession,
                            m_position1098.m_id, m_entryID, m_stamp);
            }
        } else {
            trace.info(msgPlayPositionInvalid);
        }
    } else {
        trace.warning(msgPositionUnknownEvent, update.m_id);
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::resetPlaybackMode()
{
    CHBTrace trace(&traceResetPlaybackMode);
    trace.info(msgResetPlaybackMode);
    m_state = 0;
    m_stamp = 0;
    m_entryID = 0;
    m_position = 0;
    m_timePos = 0;
    m_playmode = 0;
    m_10c8 = emptyName;
    m_contentFilter = 0;
    m_browseMode = 0;
    setPlaybackMode(CPlaybackMode(0, 2, 1, 1));
    m_model->vf16(0);
    requestSetVideoFormat(5);
}

void CPMediaPlayerPresCtrlDefaultImpl::fillLastMode(CLastMode &lastMode)
{
    CHBTrace trace(&traceFillLastMode);
    lastMode.m_56 = m_10c8;
    lastMode.m_44 = m_10d4;
}

extern const CHBTraceInfo traceSetFolderForPlayMode __asm__("d_09cf9010");
extern const CHBTraceInfo traceRequestSetPlaybackMode __asm__("d_09cf901c");
extern const char msgSetFolderForPlayMode[] __asm__("s_095fc75c");
extern const char sqlLibraryRoot[] __asm__("s_095fc5f4");
extern const char msgSetFolderNoCtrl[] __asm__("s_095fc7b4");
extern const char msgSetPlaybackMode[] __asm__("s_095fc7fc");
extern const char msgInvalidPlaybackMode[] __asm__("s_095fc848");
extern const char msgAdjustScope[] __asm__("s_095fc8c0");
extern const char msgPositionInvalid[] __asm__("s_095fc91c");
extern const char msgSetPlaybackModeNoCtrl[] __asm__("s_095fc98c");
extern const char msgAdoptPlaymode[] __asm__("s_095fc9d4");

void CPMediaPlayerPresCtrlDefaultImpl::setFolderForPlayMode(const unsigned long long &entryID, const long long &folderID,
                                                            int b, int c, const long long &contentType)
{
    CHBTrace trace(&traceSetFolderForPlayMode);
    trace.info(msgSetFolderForPlayMode, entryID, contentType);
    CHBString query(sqlLibraryRoot);
    if (m_activeCtrl)
        m_activeCtrl->setFolderForPlayMode(m_playmode, folderID, entryID, b, c, contentType, query);
    else
        trace.error(msgSetFolderNoCtrl);
    m_playmodePending = 0;
    m_model->vf16(m_playmode);
    m_tracksessions->setFolderForPlayMode(&m_model->modes()[m_playmode], m_playmode, entryID, query);
    setPlaybackMode(m_model->modes()[m_playmode]);
}

void CPMediaPlayerPresCtrlDefaultImpl::requestSetPlaybackMode(const int &mode)
{
    CHBTrace trace(&traceRequestSetPlaybackMode);
    trace.info(msgSetPlaybackMode, mode, m_playmode);
    int old = m_playmode;
    if (mode >= m_model->modes().count() || mode < 0) {
        trace.error(msgInvalidPlaybackMode, mode, m_model->modes().count());
        return;
    }
    const CPlaybackMode &playbackMode = m_model->modes()[mode];
    m_playmode = mode;
    setPlaybackMode(playbackMode);
    if (mode != old || m_playmodePending != 0 || m_model->m_228 != 2) {
        if (m_activeCtrl) {
            if (m_model->m_220 == 2) {
                trace.info(msgAdjustScope, m_playmode);
                long long stamp = m_model->playPosition().m_id;
                m_activeCtrl->adjustScope(stamp);
                m_playmodePending = 0;
            } else {
                m_playmodePending = 1;
                trace.info(msgPositionInvalid);
            }
        } else {
            trace.error(msgSetPlaybackModeNoCtrl);
        }
    } else {
        trace.info(msgAdoptPlaymode, m_playmode);
        m_model->vf16(m_playmode);
    }
}

extern const CHBTraceInfo traceSetPlayPosition __asm__("d_09cf8fb0");
extern const CHBTraceInfo traceSetPlaybackFolderPath __asm__("d_09cf9004");
extern const char msgSetPlayPosition[] __asm__("s_095fc0e0");
extern const char msgSetPlaybackFolderPath[] __asm__("s_095fca2c");
extern const char msgEmptyFolderPath[] __asm__("s_095fca94");
extern const char msgFolderPathEntry[] __asm__("s_095fcae4");

void playerSetFileName(const CHBString &name, CPMMEPlayer *player) __asm__("FUN_087ad950");

extern const CHBTraceInfo traceMmePlayState __asm__("d_09cf90a0");
extern const char msgMmePlaystate[] __asm__("s_095fc05c");
extern const char msgVideoDomain[] __asm__("s_095fc084");
extern const char msgInvalidMmePlaystate[] __asm__("s_095fc094");
extern const char fmtPresCtrlPlaystate[] __asm__("s_095fc0c8");

const char *playStateName(int state) __asm__("FUN_08f75518");
int sessionStateFromPlayState(int state) __asm__("FUN_087adb58");
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");
enum { TRACE_EVENT_USER_STRING = 0x30000020, TRACE_EVENT_PRESCTRL = 501 };

int CPMediaPlayerPresCtrlDefaultImpl::mmePlayState()
{
    int state = 0;
    CHBTrace trace(&traceMmePlayState);
    if (m_player->m_124 == 2) {
        CPlayerStatus status(m_player->m_status);
        if (trace.isEnabled(64))
            trace.debug(msgMmePlaystate, status.m_state, playStateName(status.m_state));
        state = sessionStateFromPlayState(status.m_state);
        if (state == 3 && m_dvd->m_12c == 2) {
            int domain = m_dvd->videoDomain();
            trace.info(msgVideoDomain, domain);
            if (domain == 3 || domain == 4)
                state = 10;
        }
    } else {
        trace.info(msgInvalidMmePlaystate);
    }
    char text[200];
    sprintf(text, fmtPresCtrlPlaystate, sessionStateName(state));
    TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, text);
    return state;
}

void CPMediaPlayerPresCtrlDefaultImpl::setPlayPosition(const CPlayPosition &position)
{
    CHBTrace trace(&traceSetPlayPosition);
    m_model->setPlayPosition(position);
    if ((m_model->m_playmode != m_playmode && m_playmodePending) || m_model->m_228 != 2) {
        trace.info(msgSetPlayPosition);
        requestSetPlaybackMode(m_playmode);
    }
}

void CPMediaPlayerPresCtrlDefaultImpl::setFileName(const CHBString &name)
{
    if (m_position1098.m_id != m_model->playPosition().m_id)
        playerSetFileName(name, m_player);
    m_10c8 = name;
}

void CPMediaPlayerPresCtrlDefaultImpl::setPlaybackFolderPath(CPFolderPath &path, const CHBString &name, const long long &,
                                                             const long long &entryID, int flags)
{
    CHBTrace trace(&traceSetPlaybackFolderPath);
    if (path.m_count > 0) {
        if (trace.isEnabled(64))
            trace.debug(msgSetPlaybackFolderPath, path.last().m_name.c_str(), path.count(), name.c_str(), entryID);
    } else {
        trace.warning(msgEmptyFolderPath);
    }
    m_10d4 = flags;
    CHBString file(emptyName);
    for (int i = 0; i < path.m_count; i++) {
        long long id = path[i].m_id;
        file = path[i].m_name;
        if (trace.isEnabled(64))
            trace.debug(msgFolderPathEntry, id, file.c_str(), path[i].m_title.c_str(), path[i].contentType(),
                        path[i].length(), path[i].flags());
    }
    m_model->setFolderPath(path);
    if (isDvd(m_lastMedium.m_mediaType) && m_dvd->m_state == 2) {
        m_position1098.m_id = entryID;
        m_position1098.m_time = m_dvd->status().m_position;
    }
    setFileName(name);
    setPlayPosition(CPlayPosition(m_position1098));
}

extern const CHBTraceInfo traceOnPlaybackUpdate __asm__("d_09cf9094");
extern const char msgUpdInformationError[] __asm__("s_095fcb3c");
extern const char msgUpdInformationPlayEvent[] __asm__("s_095fcb78");
extern const char msgUpdResponseCreateBookmark[] __asm__("s_095fcbb8");
extern const char msgUpdPlayOrder[] __asm__("s_095fcbf8");
extern const char msgUpdRepeatMode[] __asm__("s_095fcc2c");
extern const char msgUpdPlayState[] __asm__("s_095fcc60");
extern const char msgUpdScanMode[] __asm__("s_095fcc94");
extern const char msgUpdZoneId[] __asm__("s_095fccc8");
extern const char msgUpdPlayMode[] __asm__("s_095fccf8");
extern const char msgUpdDevicePlayState[] __asm__("s_095fcd2c");
extern const char msgUpdAudioInfo[] __asm__("s_095fcd68");
extern const char msgUpdVideoInfo[] __asm__("s_095fcd9c");
extern const char msgUpdSkipPreview[] __asm__("s_095fcdf8");
extern const char msgUpdOutputAttributes[] __asm__("s_095fce30");
extern const char msgUpdImplVersion[] __asm__("s_095fce6c");
extern const char msgUpdNop[] __asm__("s_095fcea4");
extern const char msgUpdUnknown[] __asm__("s_095fced4");
extern const char msgPlayevent[] __asm__("s_095fcf0c");
extern const char msgTrackChanged[] __asm__("s_095fcf40");
extern const char msgNoCachedFolder[] __asm__("s_095fcfa8");
extern const char msgErrorFid[] __asm__("s_095fcff8");
extern const char msgPlayState[] __asm__("s_095fd020");
extern const char msgIgnoreStopped[] __asm__("s_095fd048");
extern const char msgNewPlaystate[] __asm__("s_095fd0b4");
extern const char msgPlaystateNoSession[] __asm__("s_095fd0e0");
extern const char msgInvalidPlaystate[] __asm__("s_095fd134");
extern const char msgUnsupportedEvent[] __asm__("s_095fd170");

const char *playEventName(int event) __asm__("FUN_08f75694");
const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");

void CPMediaPlayerPresCtrlDefaultImpl::onPlaybackUpdate(const CMmePlaybackUpdate &update)
{
    if (!isActive())
        return;
    CHBTrace trace(&traceOnPlaybackUpdate);
    switch (update.id()) {
    case 0x80000000:
        trace.info(msgUpdInformationError);
        break;
    case 0x80000002:
    case 0xc0000000:
        break;
    case 0x80000001:
        trace.info(msgUpdInformationPlayEvent);
        break;
    case 0x80000003:
        trace.info(msgUpdResponseCreateBookmark);
        break;
    case 0xc0000001:
        trace.info(msgUpdPlayOrder);
        break;
    case 0xc0000002:
        trace.info(msgUpdRepeatMode);
        break;
    case 0xc0000003:
        trace.info(msgUpdPlayState);
        break;
    case 0xc0000004:
        trace.info(msgUpdScanMode);
        break;
    case 0xc0000005:
        trace.info(msgUpdZoneId);
        break;
    case 0xc0000007:
        trace.info(msgUpdPlayMode);
        break;
    case 0xc0000009:
        trace.info(msgUpdDevicePlayState);
        break;
    case 0xc000000d:
        trace.info(msgUpdAudioInfo);
        break;
    case 0xc000000a: {
        m_videoInfo = m_player->m_videoInfo;
        int system = m_videoInfo.m_system;
        int format = m_videoInfo.m_format;
        switch (system) {
        case 2:
            if (format == 2)
                m_videoStandard = 4;
            else
                m_videoStandard = 3;
            break;
        case 1:
            if (format == 2)
                m_videoStandard = 2;
            else
                m_videoStandard = 1;
            break;
        default:
            m_videoStandard = 0;
            break;
        }
        trace.info(msgUpdVideoInfo, system, format, m_videoInfo.m_width, m_videoInfo.m_height, m_videoStandard);
        requestSetVideoFormat(m_model->videoFormat());
        break;
    }
    case 0xc000000b:
        trace.info(msgUpdSkipPreview);
        break;
    case 0xc000000c:
        trace.info(msgUpdOutputAttributes);
        break;
    case 0xfffffffe:
        trace.info(msgUpdImplVersion);
        break;
    case 0xffffffff:
        trace.info(msgUpdNop);
        break;
    default:
        trace.warning(msgUpdUnknown, update.id());
        break;
    }
    switch (update.id()) {
    case 0x80000001: {
        int event = m_player->m_playEvent;
        const long long &fid = m_player->m_playEventFid;
        if (trace.isEnabled(64))
            trace.debug(msgPlayevent, playEventName(event), fid);
        switch (event) {
        case 0:
            if (m_activeCtrl) {
                CPlayPosition position;
                position.m_id = fid;
                position.m_time = m_timePos;
                CPFolderPath path;
                CHBString folder;
                CHBString file;
                int flags;
                m_state = 1;
                m_stamp = m_model->playPosition().m_id;
                m_entryID = position.m_id;
                m_10c8 = emptyName;
                m_position = 0;
                if (m_activeCtrl->getCachedFolder(position, path, folder, file, flags)) {
                    if (trace.isEnabled(64))
                        trace.debug(msgTrackChanged, position.m_id, position.m_time, folder.c_str());
                    CPFolderPath &current = m_model->m_folderPath;
                    m_position1098 = position;
                    if (current.m_count <= 0
                        || (path.m_count > 0 && current.last().m_id != ((const CPFolderPath &)path).last().m_id)) {
                        setPlaybackFolderPath(path, file, 0, position.m_id, flags);
                    } else {
                        setFileName(file);
                        setPlayPosition(CPlayPosition(m_position1098));
                    }
                } else {
                    trace.info(msgNoCachedFolder);
                }
                if (m_10e0) {
                    modelClearFlag(m_model, 0xc0000005);
                    m_model->vf17(m_model->m_19c);
                    m_10e0 = 0;
                    m_tracksessions->playmodeChanged();
                }
                m_10d8 = 1;
            }
            break;
        case 3:
            if (m_activeCtrl)
                m_activeCtrl->playNextFolder(m_model->m_folderPath, m_position1098);
            break;
        }
        break;
    }
    case 0x80000000: {
        int state = m_player->m_168;
        const int &type = m_player->m_errorType;
        const int &reason = m_player->m_errorReason;
        long long fid = m_player->errorFid();
        trace.info(msgErrorFid, fid, errorTypeName(type), errorReasonName(reason));
        if (state == 2 && type == 1) {
            switch (reason) {
            case 13:
            case 21:
            case 23:
                m_10e0 = 1;
                if (m_model->playPosition().m_id != fid || m_model->m_20c != 2 || m_model->m_220 != 2) {
                    if (m_activeCtrl) {
                        m_position1098.m_id = fid;
                        m_position1098.m_time = 0;
                        m_activeCtrl->restartAt(fid);
                        m_10d8 = 1;
                    }
                }
                break;
            }
        }
        break;
    }
    case 0xc0000000:
        onPositionUpdate(update);
        break;
    case 0xc0000003:
        trace.info(msgPlayState);
        if (m_player->m_124 == 2) {
            int state = mmePlayState();
            if (m_tracksessions->isTracksessionSet()) {
                if (m_model->m204() == 2 && state == 4 && m_model->playbackState() == 11) {
                    trace.info(msgIgnoreStopped);
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(msgNewPlaystate, sessionStateName(state));
                    m_model->vf7(state);
                }
            } else if (trace.isEnabled(64)) {
                trace.debug(msgPlaystateNoSession, state, sessionStateName(state));
            }
        } else {
            trace.info(msgInvalidPlaystate);
        }
        break;
    case 0xc0000002:
    case 0xc000000a:
    case 0xc000000b:
    case 0xc000000d:
        break;
    default:
        trace.warning(msgUnsupportedEvent, update.id());
        break;
    }
}

extern const CHBTraceInfo traceSetDeviceIsReadyForPlayback __asm__("d_09cf8fd4");
extern const char msgReadyNoCtrl[] __asm__("s_095fc5a0");
extern const char msgPlaymodeRange[] __asm__("s_095fc61c");
extern const char msgPlaymodeListEmpty[] __asm__("s_095fc644");
extern const char msgIgnorePlaybackMode[] __asm__("s_095fc65c");
extern const char msgSetDeviceIsReady[] __asm__("s_095fc6b4");

void CPMediaPlayerPresCtrlDefaultImpl::setDeviceIsReadyForPlayback(const unsigned long long &entryID,
                                                                   const long long &folderID, const int b, int c,
                                                                   const long long &contentType)
{
    CHBTrace trace(&traceSetDeviceIsReadyForPlayback);
    if (!m_activeCtrl) {
        trace.error(msgReadyNoCtrl);
        return;
    }
    CHBString query(sqlLibraryRoot);
    if (m_playmode >= m_model->m_modes.m_count || m_playmode < 0) {
        trace.warning(msgPlaymodeRange, m_model->m_modes.m_count, m_playmode);
        if (m_model->m_modes.m_count > 0)
            m_playmode = 0;
        else
            trace.warning(msgPlaymodeListEmpty);
    }
    if (m_model->m_228 == 2 || m_playmodePending) {
        trace.info(msgIgnorePlaybackMode);
        m_playmodePending = 0;
        m_model->vf16(m_playmode);
    }
    trace.info(msgSetDeviceIsReady, entryID, m_entryID, folderID, m_state, m_playmode, m_timePos, contentType);
    m_activeCtrl->setFolderForPlayMode(m_playmode, folderID, entryID, b, c, contentType, query);
    if (entryID != m_entryID && entryID > 0) {
        if (m_entryID != 0)
            m_timePos = 0;
        m_entryID = entryID;
    }
    m_tracksessions->setDeviceIsReadyForPlayback(m_entryID, m_timePos, query, CHBString(emptyName));
    setPlaybackMode(m_model->modes()[m_playmode]);
}
