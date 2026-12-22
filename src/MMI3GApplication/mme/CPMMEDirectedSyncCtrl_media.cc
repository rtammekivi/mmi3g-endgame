/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN17SAutoplayPositionC1ERKS_=0x08794d34 _ZN17SAutoplayPositionD1Ev=0x087944d0 _ZN17CDSyncBrowseStateC1Ev=0x08774138 _ZN17CDSyncBrowseStateD1Ev=0x08776de8 _ZN15CDSyncSourceKeyD1Ev=0x091825ec _ZTV21CPMMEDirectedSyncCtrl=0x095f958c _ZN13CDSyncSubCtrlD2Ev=0x0878a408 _ZN17CDSyncMmeListenerD2Ev=0x08466704 _ZN19CDSyncDriveListenerD2Ev=0x0844d5d8 _ZN18CDSyncSyncListenerD2Ev=0x0918de38 _ZN21CPMMEDirectedSyncDataD1Ev=0x0879724c _ZN17CMMEDSyncAutoplayD1Ev=0x087d1304 _ZN19CDSyncTracksessionsD1Ev=0x087cf620 _ZN18CDSyncListHandlingD1Ev=0x087ccb88 _ZN19CDSyncPendingMediumD1Ev=0x087935f4 _ZN17CPDSyncFullNameTrD1Ev=0x08793814 _ZN17CPDSyncMetaInfoTrD1Ev=0x087938c8 _ZN14CDSyncDetailTrD1Ev=0x08793a10 _ZN23CPDSyncPlaybackFolderTrD1Ev=0x08794504 _ZN15CPDSyncRatingTrD1Ev=0x08793b30 _ZN15SPlayModeFolderD1Ev=0x08794540 _ZN14CDSyncSlotListD1Ev=0x080728e0 _ZN21CPMMEDirectedSyncCtrlD1Ev=0x08794924 */
#include "CPMMEDirectedSyncCtrl.h"

extern const CHBTraceInfo traceFolderForPlayMode __asm__("d_09cf8f38");
extern const CHBTraceInfo traceFindDevice __asm__("d_09cf8ea8");
extern const CHBTraceInfo traceSetEnabled __asm__("d_09cf8f68");
extern const CHBTraceInfo traceActivateMedium __asm__("d_09cf8e90");
extern const CHBTraceInfo traceAutoplayFolder __asm__("d_09cf8ec0");
extern const CHBTraceInfo traceFolderForSetTrack __asm__("d_09cf8f44");
extern const CHBTraceInfo tracePlaybackFolderPath __asm__("d_09cf8f50");
extern const CHBTraceInfo traceFindMediumInSlot __asm__("d_09cf8e6c");
extern const CHBTraceInfo traceMediaListChanged __asm__("d_09cf8eb4");
extern const CHBTraceInfo traceSwitchSlot __asm__("d_09cf8ed8");
extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf8f20");
extern const char sPlayModeCached[] __asm__("s_095f9700");
extern const char sPlayModeQuery[] __asm__("s_095f9748");
extern const char sPlayModeNoFacade[] __asm__("s_095f977c");
extern const char sMediumBelongsToDevice[] __asm__("s_095f997c");
extern const char sMediumBelongsToCdc[] __asm__("s_095f99ac");
extern const char sEnable[] __asm__("s_095f9a10");
extern const char sDisable[] __asm__("s_095f9a18");
extern const char sSetEnabled[] __asm__("s_095f9a20");
extern const char sEnabled[] __asm__("s_095f9a48");
extern const char sDisabled[] __asm__("s_095f9a50");
extern const char sAlreadyEnabled[] __asm__("s_095f9a5c");
extern const char sMme[] __asm__("s_095f9a84");
extern const char sSettingActiveMedia[] __asm__("s_095f9a88");
extern const char sNoFile[] __asm__("s_095f9b04");
extern const char sAutoplayFinished[] __asm__("s_095f9b68");
extern const char sNoTitle[] __asm__("s_095f9b98");
extern const char sNoTracks[] __asm__("s_095f9b9c");
extern const char sAutoplayFailed[] __asm__("s_095f9bc4");
extern const char sAutoplayWrongStatus[] __asm__("s_095f9be8");
extern const char sSetTrackCached[] __asm__("s_095f9c54");
extern const char sSetTrackQuery[] __asm__("s_095f9cac");
extern const char sSetTrackNoFacade[] __asm__("s_095f9ce0");
extern const char sPlaybackPathCached[] __asm__("s_095f9d2c");
extern const char sPlaybackPathQuery[] __asm__("s_095f9d8c");
extern const char sPlaybackPathAbort[] __asm__("s_095f9dc4");
extern const char sPlaybackPathNoFacade[] __asm__("s_095f9e1c");
extern const char sMediumNotReady[] __asm__("s_095f9e68");
extern const char sMediumInSlot[] __asm__("s_095f9e9c");
extern const char sSlotOnMediaList[] __asm__("s_095f9ed0");
extern const char sMediaPending[] __asm__("s_095f9f40");
extern const char sPendingNotCdc[] __asm__("s_095f9fac");
extern const char sSettingPending[] __asm__("s_095f9fe4");
extern const char sCdcNotActive[] __asm__("s_095fa020");
extern const char sSwitchNotEnabled[] __asm__("s_095fa588");
extern const char sCheckingSwitch[] __asm__("s_095fa5d0");
extern const char sMediumEntry[] __asm__("s_095fa604");
extern const char sMoveToSlot[] __asm__("s_095fa638");
extern const char sSlotChangeUnneeded[] __asm__("s_095fa674");
extern const char sPickupInfoInvalid[] __asm__("s_095fa6a0");
extern const char sTrue[] __asm__("s_095fa6c4");
extern const char sFalse[] __asm__("s_095fa6cc");
extern const char sRequestSetActiveMedia[] __asm__("s_095fa6d4");
extern const char sMediumAlreadyActive[] __asm__("s_095fa728");
extern const char sWaitingForCdc[] __asm__("s_095fa78c");
extern const char sRestoringCdc[] __asm__("s_095fa7e4");
extern const char sCdcNotReady[] __asm__("s_095fa81c");
extern const char sCdcReady[] __asm__("s_095fa878");
extern const char sSlotNotOnMediaList[] __asm__("s_095fa8c0");
extern const char sPickupSlotUnknown[] __asm__("s_095fa8f4");

void CPMMEDirectedSyncCtrl::getFolderForPlayMode(const long long &entryID)
{
    CHBTrace trace(&traceFolderForPlayMode);
    if (entryID == m_cachedPlayMode.entryID) {
        trace.info(sPlayModeCached, entryID);
        m_responses->responseFolderForPlayMode(entryID, m_cachedPlayMode.folderID, m_cachedPlayMode.title,
                                               m_cachedPlayMode.path, 0);
        return;
    }
    if (m_facade != 0) {
        if (!m_playModeFolder.isPending()) {
            trace.info(sPlayModeQuery, entryID);
            m_playModeFolder.setRequest(entryID, m_data.getPosition().getMediumId());
            m_playModeFolder.start(m_facade);
        }
    } else {
        trace.error(sPlayModeNoFacade);
    }
}

CMediumLookup CPMMEDirectedSyncCtrl::findDevice(const unsigned long long &mediumID, long long &deviceID)
{
    CHBTrace trace(&traceFindDevice);
    const CMediumInfo &medium = m_responses->getMedium(mediumID);
    if (medium.m_deviceType == 0 || medium.m_key <= 0)
        return MEDIUM_UNKNOWN;
    if (m_data.getPosition().getDeviceId() == medium.m_key) {
        deviceID = medium.m_key;
        trace.info(sMediumBelongsToDevice, mediumID, deviceID);
        return MEDIUM_ON_ACTIVE_DEVICE;
    }
    deviceID = medium.m_key;
    if (m_data.getDeviceType() == DEVICE_TYPE_CDC && medium.m_deviceType == DEVICE_TYPE_CDC) {
        if (trace.isEnabled(64))
            trace.debug(sMediumBelongsToCdc, mediumID, deviceID, m_data.getPosition().getMediumId(), m_data.getPosition().getDeviceId());
        return MEDIUM_ON_ACTIVE_DEVICE;
    }
    return MEDIUM_ON_OTHER_DEVICE;
}

void CPMMEDirectedSyncCtrl::setEnabled(const int &enabled)
{
    CHBTrace trace(&traceSetEnabled);
    trace.info(sSetEnabled, enabled ? sEnable : sDisable);
    if (m_data.isEnabled() == enabled) {
        trace.warning(sAlreadyEnabled, enabled ? sEnabled : sDisabled);
        return;
    }
    if (enabled == 1) {
        connect();
        m_facade = getDmsFacade(CHBString(sMme));
        m_data.setEnabled(enabled);
        m_listHandling.setEnabled(enabled);
    } else {
        m_data.setEnabled(enabled);
        reset();
        m_listHandling.setEnabled(enabled);
        m_autoplay.cancel();
        if (m_facade != 0) {
            m_facade->disconnect(0, 0);
            m_facade = 0;
        }
        disconnect();
    }
}

void CPMMEDirectedSyncCtrl::activateMedium()
{
    CHBTrace trace(&traceActivateMedium);
    if (m_data.isEnabled() == 1) {
        if (trace.isEnabled(64))
            trace.debug(sSettingActiveMedia, m_data.getPosition().getMediumId());
        m_pendingSlot = -1;
        m_data.setControlStatus(CONTROL_STATUS_SETTING_MEDIUM);
        reset();
        m_responses->responseSource(m_data.getSource());
        m_responses->responseContentFilter(m_data.getPosition().getContentFilter());
        CDSyncBrowseState state;
        m_tracksessions.getBrowseState(state);
        m_responses->responseBrowseState(state);
        CPMMEDirectedSyncCtrl *self = this;
        CAutoplayListener *listener = self;
        m_autoplay.start(listener);
    }
}

CPMMEDirectedSyncCtrl::~CPMMEDirectedSyncCtrl()
{
    setEnabled(0);
    m_fullName.disconnect();
    m_metaInfo.disconnect();
    m_detail.disconnect();
    m_playbackFolder.disconnect();
    m_setTrackFolder.disconnect();
    m_playModeFolder.disconnect();
    m_drive->disconnect();
    m_mme->disconnect();
    m_syncManager->disconnect();
}

void CPMMEDirectedSyncCtrl::onAutoplayFolder(int result, const CFolderPath &folders)
{
    CHBTrace trace(&traceAutoplayFolder);
    if (m_data.getControlStatus() == CONTROL_STATUS_AUTOPLAY) {
        m_data.setControlStatus(CONTROL_STATUS_IDLE);
        switch (result) {
        case AUTOPLAY_SUCCEEDED:
            if (trace.isEnabled(64))
                trace.debug(sAutoplayFinished, folders.last().id);
            m_listHandling.changeFolder(folders);
            m_responses->responseAutoplay(0, folders.last().id, CHBString(sNoTitle), folders, 0);
            break;
        case AUTOPLAY_NO_TRACKS:
            trace.info(sNoTracks);
            m_responses->responseEntriesCount(0);
            break;
        default:
            trace.error(sAutoplayFailed);
            m_responses->responseEntriesCount(0);
            break;
        }
    } else {
        trace.error(sAutoplayWrongStatus, controlStatusName(m_data.getControlStatus()));
    }
}

void CPMMEDirectedSyncCtrl::getFolderForSetTrack(const long long &entryID)
{
    CHBTrace trace(&traceFolderForSetTrack);
    CPlaylistEntry entry;
    const CDSyncTracklistCache &cache = m_listHandling.getCache();
    if (cache.find(entryID, entry, 0) == 1) {
        CHBString title;
        getFolderTitle(cache.getFolderPath(), title);
        if (trace.isEnabled(64))
            trace.debug(sSetTrackCached, entryID, entry.name.c_str(), title.c_str());
        m_responses->responseFolderForSetTrack(entryID, cache.getFolderPath().last().id, title, cache.getFolderPath(), 0);
        return;
    }
    if (m_facade != 0) {
        if (!m_setTrackFolder.isPending()) {
            trace.info(sSetTrackQuery, entryID);
            m_setTrackFolder.setRequest(entryID, m_data.getPosition().getMediumId());
            m_setTrackFolder.start(m_facade);
        }
    } else {
        trace.error(sSetTrackNoFacade);
    }
}

void CPMMEDirectedSyncCtrl::getPlaybackFolderPath(const long long &entryID)
{
    CHBTrace trace(&tracePlaybackFolderPath);
    CPlaylistEntry entry;
    const CDSyncTracklistCache &cache = m_listHandling.getCache();
    int cached = cache.find(entryID, entry, 0) == 1 && cache.getFolderPath().size() > 0;
    if (cached) {
        if (trace.isEnabled(64))
            trace.debug(sPlaybackPathCached, entryID, entry.name.c_str(), cache.getFolderPath().last().id,
                        cache.getFolderPath().last().name.c_str());
        m_responses->responsePlaybackFolderPath(cache.getFolderPath(), entry.name, 0, entryID, 0);
        return;
    }
    if (m_facade != 0) {
        if (!m_playbackFolder.isPending()) {
            trace.info(sPlaybackPathQuery, entryID);
            m_playbackFolder.setRequest(entryID, m_data.getPosition().getMediumId());
            m_playbackFolder.start(m_facade);
        } else if (entryID != m_playbackFolder.getEntryID()) {
            trace.info(sPlaybackPathAbort, m_playbackFolder.getEntryID(), entryID);
            m_playbackFolder.abort();
            m_playbackFolder.setRequest(entryID, m_data.getPosition().getMediumId());
            m_playbackFolder.start(m_facade);
        }
    } else {
        trace.error(sPlaybackPathNoFacade);
    }
}

int CPMMEDirectedSyncCtrl::getCachedFolder(const long long &entryID, CFolderPath &path, CHBString &title,
                                           CHBString &file, int &flags)
{
    CPlaylistEntry entry;
    const CDSyncTracklistCache &cache = m_listHandling.getCache();
    file = sNoFile;
    flags = 0;
    int cached = cache.find(entryID, entry, 0) == 1 && cache.getFolderPath().size() > 0;
    if (cached) {
        path = cache.getFolderPath();
        getFolderTitle(cache.getFolderPath(), title);
        return 1;
    }
    return 0;
}

static inline int mediumNotReady() { return 0; }
static inline int mediumReady() { return 1; }

int CPMMEDirectedSyncCtrl::findMediumInSlot(int slot, long long &mediumID, long long &deviceID)
{
    CHBTrace trace(&traceFindMediumInSlot);
    CDSyncMediumList &media = m_responses->getMedia();
    int found = 0;
    int i = 0;
    int cdcSlot = 0;
    for (; i < media.size(); i++) {
        if (media[i].m_deviceType == DEVICE_TYPE_CDC) {
            if (cdcSlot == slot) {
                found = 1;
                break;
            }
            cdcSlot++;
        }
    }
    if (found) {
        const CMediumInfo &medium = media[i];
        if (medium.m_mediaType == 10 || medium.m_mediaType == 11 || medium.m_28[1] != 0 || medium.m_fullId == 0) {
            trace.warning(sMediumNotReady, medium.m_fullId, slot, medium.m_mediaType, medium.m_28[1]);
            return mediumNotReady();
        }
        trace.info(sMediumInSlot, medium.m_fullId, slot, medium.m_mediaType, medium.m_28[1]);
        mediumID = medium.m_fullId;
        deviceID = medium.m_key;
        return mediumReady();
    }
    return 0;
}

void CPMMEDirectedSyncCtrl::onMediaListChanged()
{
    CHBTrace trace(&traceMediaListChanged);
    if (m_data.isEnabled() && (m_pendingMedium.isSet() || m_pendingSlot >= 0)) {
        if (m_data.getDeviceType() == DEVICE_TYPE_CDC) {
            if (m_pendingSlot >= 0) {
                SAutoplayPosition position(m_data.position);
                if (findMediumInSlot(m_pendingSlot, position.mediumId, position.deviceId)) {
                    trace.info(sSlotOnMediaList, m_pendingSlot, position.mediumId, position.deviceId);
                    setMedium(position.mediumId, position.deviceId);
                }
            } else {
                unsigned long long mediumID = m_pendingMedium.getMediumID();
                long long deviceID = m_pendingMedium.getDeviceID();
                trace.info(sMediaPending, mediumID);
                EMediumLookup lookup = findDevice(mediumID, deviceID);
                if (lookup == MEDIUM_ON_OTHER_DEVICE) {
                    trace.info(sPendingNotCdc);
                    m_pendingMedium.clear();
                } else if (lookup == MEDIUM_ON_ACTIVE_DEVICE) {
                    trace.info(sSettingPending);
                    m_pendingMedium.clear();
                    setMedium(mediumID, deviceID);
                }
            }
        } else {
            trace.error(sCdcNotActive, m_pendingMedium.getMediumID());
            m_pendingMedium.clear();
        }
    }
    CDSyncMediumList &media = m_responses->getMedia();
    m_cdcMediumCount = 0;
    for (int i = 0; i < media.size(); i++) {
        if (media[i].m_deviceType == DEVICE_TYPE_CDC)
            m_cdcMediumCount++;
    }
}

int CPMMEDirectedSyncCtrl::switchSlot()
{
    CHBTrace trace(&traceSwitchSlot);
    if (!m_data.isEnabled()) {
        trace.warning(sSwitchNotEnabled);
        return 0;
    }
    int moving = 0;
    if (m_data.getDeviceType() == DEVICE_TYPE_CDC) {
        trace.info(sCheckingSwitch);
        CDSyncMediumList &media = m_responses->getMedia();
        int slot = 0;
        for (int i = 0; i < media.size(); i++) {
            const CMediumInfo &medium = media[i];
            trace.info(sMediumEntry, medium.m_fullId, medium.m_key, medium.m_deviceType);
            if (medium.m_deviceType == DEVICE_TYPE_CDC) {
                if (m_data.getPosition().getMediumId() == medium.m_fullId) {
                    const SPickupInfo &pickup = m_drive->getPickupInfo();
                    if (m_drive->getPickupInfoStatus() == PROPERTY_VALID) {
                        if (pickup.slot != slot) {
                            moving = 1;
                            if (trace.isEnabled(64))
                                trace.debug(sMoveToSlot, slot, pickup.slot);
                            m_drive->moveToSlot(slot);
                        } else {
                            trace.info(sSlotChangeUnneeded, slot);
                        }
                    } else {
                        trace.error(sPickupInfoInvalid);
                    }
                    break;
                }
                slot++;
            }
        }
    }
    return moving;
}

void CPMMEDirectedSyncCtrl::requestSetActiveMedia(const SAutoplayPosition &position)
{
    CHBTrace trace(&traceSetActiveMedia);
    trace.info(sRequestSetActiveMedia, position.deviceId, position.mediumId, position.contentFilter ? sTrue : sFalse);
    if (m_data.isMediumSet() && m_data.isEnabled() && m_data.getControlStatus() != 1) {
        if (m_data.getMediumID() == position.mediumId && m_data.getDeviceID() == position.deviceId) {
            if (m_data.getControlStatus() != CONTROL_STATUS_IDLE)
                trace.warning(sMediumAlreadyActive, position.mediumId, m_data.getControlStatus());
        } else if (position.mediumId == 0 && m_data.getDeviceType() == DEVICE_TYPE_CDC) {
            switch (m_data.getControlStatus()) {
            case CONTROL_STATUS_RESTORING:
            case CONTROL_STATUS_SWITCHING_SLOT:
                trace.warning(sWaitingForCdc, controlStatusName(m_data.getControlStatus()));
                return;
            }
        }
    }
    reset();
    m_data.setControlStatus(position.mediumId == 0 ? CONTROL_STATUS_RESTORING : CONTROL_STATUS_SETTING_MEDIUM);
    m_data.setPosition(position, position.mediumId == 0);
    m_autoplay.cancel();
    if (position.mediumId != 0) {
        if (!switchSlot())
            activateMedium();
        else
            m_data.setControlStatus(CONTROL_STATUS_SWITCHING_SLOT);
    } else {
        const SPickupInfo &pickup = m_drive->getPickupInfo();
        if (m_drive->getPickupInfoStatus() == PROPERTY_VALID) {
            m_pendingSlot = pickup.slot;
            trace.info(sRestoringCdc, m_pendingSlot);
            CDSyncMediumList &media = m_responses->getMedia();
            int cdcSlot = 0;
            int found = 0;
            int i;
            for (i = 0; i < media.size(); i++) {
                if (media[i].m_deviceType == DEVICE_TYPE_CDC) {
                    if (cdcSlot == m_pendingSlot) {
                        found = 1;
                        break;
                    }
                    cdcSlot++;
                }
            }
            if (found) {
                const CMediumInfo &medium = media[i];
                if (medium.m_mediaType == 10 || medium.m_mediaType == 11 || medium.m_28[1] != 0 || medium.m_fullId == 0) {
                    trace.warning(sCdcNotReady, m_pendingSlot, medium.m_mediaType, medium.m_28[1]);
                } else {
                    trace.info(sCdcReady, m_pendingSlot, medium.m_fullId, medium.m_key);
                    setMedium(medium.m_fullId, medium.m_key);
                }
            } else {
                trace.warning(sSlotNotOnMediaList, m_pendingSlot);
            }
        } else {
            trace.error(sPickupSlotUnknown);
        }
    }
}
