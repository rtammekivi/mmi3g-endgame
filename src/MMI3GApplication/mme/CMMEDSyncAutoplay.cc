/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CMMEDSyncAutoplay.h"

extern const AutoplayHandler handlerRootFolder __asm__("d_09627474");
extern const AutoplayHandler handlerMedium __asm__("d_09627884");
extern const CHBTraceInfo traceAutoplaySelectRootFolder __asm__("d_09cfa474");
extern const CHBTraceInfo traceAutoplaySyncNotification __asm__("d_09cfa438");
extern const CHBTraceInfo traceAutoplayRootFolder __asm__("d_09cfa468");
extern const CHBTraceInfo traceAutoplayMedium __asm__("d_09cfa42c");
extern const CHBTraceInfo traceAutoplayStart __asm__("d_09cfa498");
extern const char sMMEDSyncAutoplaySelectRootFolderOfMedium[] __asm__("s_09627428");
extern const char sDSSelectRootFolder[] __asm__("s_09627460");
extern const char sMMEDSyncAutoplayReadyToContinueAutoplayOnMsid[] __asm__("s_0962747c");
extern const char sMMEDSyncAutoplayFailedToGetTheSynchronizedMedia[] __asm__("s_096274b8");
extern const char sMMEDSyncAutoplayFailedToSelectTheRootFolder[] __asm__("s_096274fc");
extern const char sFmt[] __asm__("s_09627544");
extern const char sMMEDSyncAutoplayGotRootFolderOnMsidTracks[] __asm__("s_09627548");
extern const char sMMEDSyncAutoplayTheRootFolderCouldNotBe[] __asm__("s_09627590");
extern const char sMMEDSyncAutoplayFailedToAcknowledgeTheMediumError[] __asm__("s_096275e4");
extern const char sMMEDSyncAutoplaySuspendingAutoplayBecauseTheMediumIs[] __asm__("s_0962762c");
extern const char sMMEDSyncAutoplayFailedToGetTheSynchronizedMedia2[] __asm__("s_096276ac");
extern const char sMMEDSyncAutoplayTheAutostartMediumIsNotActive[] __asm__("s_096276f0");
extern const char sCannotStartAutoplayInvalidMsidOrDeviceID[] __asm__("s_09627740");
extern const char sMMEDSyncAutoplayStartingAutoplayWith[] __asm__("s_0962777c");
extern const char sDeviceId[] __asm__("s_096277a8");
extern const char sMediaId[] __asm__("s_096277c0");
extern const char sEntryId[] __asm__("s_096277d8");
extern const char sFilename[] __asm__("s_096277f0");
extern const char sTime[] __asm__("s_09627804");
extern const char sContentFilterIs[] __asm__("s_0962782c");
extern const char sTrue[] __asm__("s_0962781c");
extern const char sFalse[] __asm__("s_09627824");
extern const char sFmt2[] __asm__("s_09627848");
extern const char sFmt3[] __asm__("s_09627854");
extern const char sFolderPath[] __asm__("s_09627860");
extern const char sDSGetMedium[] __asm__("s_09627874");

void CMMEDSyncAutoplay::selectRootFolder()
{
    CHBTrace trace(&traceAutoplaySelectRootFolder);
    if (trace.isEnabled(64))
        trace.debug(sMMEDSyncAutoplaySelectRootFolderOfMedium, m_medium->position.mediumId);
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64((unsigned long long)m_medium->position.mediumId));
    builder.append(CHBVariant64((unsigned long long)m_medium->position.mediumId));
    CHBVariant64 arguments(builder.list());
    CHBString sql(sDSSelectRootFolder);
    m_queries.select(handlerRootFolder, 0, -1, sql, 0, -1, 0, 0, &arguments, -1);
}

void CMMEDSyncAutoplay::onSyncNotification(const SSyncNotification &notification)
{
    CHBTrace trace(&traceAutoplaySyncNotification);
    if (m_listener != 0 && m_state == AUTOPLAY_WAIT_FOR_SYNC && notification.id == SYNC_NOTIFICATION_MEDIA_SYNCHRONIZED) {
        int status = m_syncManager->status;
        const CSyncedMediumList &media = m_syncManager->getMedia();
        if (status == 2) {
            for (int i = 0; i < media.size(); i++) {
                if (media[i].mediumId == m_medium->position.mediumId && (media[i].flags & 8) > 0) {
                    if (trace.isEnabled(64))
                        trace.debug(sMMEDSyncAutoplayReadyToContinueAutoplayOnMsid, m_medium->position.mediumId);
                    continueAutoplay();
                    break;
                }
            }
        } else {
            trace.error(sMMEDSyncAutoplayFailedToGetTheSynchronizedMedia, m_syncManager->status);
        }
    }
}

void CMMEDSyncAutoplay::vcRootFolder(const int &error, CMediaResultSet *result)
{
    CHBTrace trace(&traceAutoplayRootFolder);
    bool failed = error != 0;
    if (failed) {
        trace.error(sMMEDSyncAutoplayFailedToSelectTheRootFolder, error);
        notifyFailed();
        return;
    }
    if (result->rowCount() != 0) {
        CMediaRow row;
        CHBVariant64 value;
        CPlaylistEntry folder;
        for (unsigned i = 0; i <= 1 && i < (unsigned)result->rowCount(); i++) {
            result->row(i, row);
            value = row.get(1);
            if (value.toInt() == 0) {
                value = row.get(0);
                folder.id = value.toUInt64();
            } else {
                m_trackCount = value.toUInt64();
            }
        }
        folder.name = sFmt;
        folder.displayName = folder.name;
        folder.type = 4;
        folder.m_20 = 0;
        trace.info(sMMEDSyncAutoplayGotRootFolderOnMsidTracks, m_medium->position.getMediumId(),
                   folder.getId(), m_trackCount);
        m_folders.clear();
        m_folders.append(folder);
        notifyFolder();
    } else {
        trace.error(sMMEDSyncAutoplayTheRootFolderCouldNotBe);
        notifyFailed();
    }
}

void CMMEDSyncAutoplay::vcMedium(const int &error, CMediaResultSet *result)
{
    CHBTrace trace(&traceAutoplayMedium);
    int status = error;
    int failed = status != 0;
    if (failed) {
        trace.error(sMMEDSyncAutoplayFailedToAcknowledgeTheMediumError, status);
        notifyFailed();
        return;
    }
    if (result->rowCount() != 0) {
        m_syncManager->requestSyncedMedia(m_medium->position.getDeviceId(), 0, m_medium->position.getMediumId(), 0, 0);
        const CSyncedMediumList &media = m_syncManager->getMedia();
        if (m_syncManager->status == 2) {
            bool found = false;
            for (int i = 0; i < media.size(); i++) {
                if (media[i].mediumId == m_medium->position.mediumId && (media[i].flags & 8) > 0) {
                    found = true;
                    break;
                }
            }
            if (found) {
                continueAutoplay();
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sMMEDSyncAutoplaySuspendingAutoplayBecauseTheMediumIs, m_medium->position.mediumId);
                m_state = AUTOPLAY_WAIT_FOR_SYNC;
            }
        } else {
            trace.error(sMMEDSyncAutoplayFailedToGetTheSynchronizedMedia2, m_syncManager->status);
        }
    } else {
        trace.warning(sMMEDSyncAutoplayTheAutostartMediumIsNotActive);
        cancel();
    }
}

void CMMEDSyncAutoplay::start(CAutoplayListener *listener)
{
    CHBTrace trace(&traceAutoplayStart);
    if (m_medium->position.mediumId <= 0 || m_medium->position.deviceId <= 0) {
        if (trace.isEnabled(2))
            trace.critical(sCannotStartAutoplayInvalidMsidOrDeviceID, m_medium->position.getMediumId(), m_medium->position.getDeviceId());
        return;
    }
    cancel();
    m_medium->setControlStatus(5);
    CHBString path;
    const CPMMEDirectedSyncData *medium = m_medium;
    m_listener = listener;
    const SAutoplayPosition &position = medium->position;
    if (trace.isEnabled(8)) {
        CHBString folder;
        trace.info(sMMEDSyncAutoplayStartingAutoplayWith);
        trace.info(sDeviceId, medium->position.deviceId);
        trace.info(sMediaId, position.mediumId);
        trace.info(sEntryId, position.entryId);
        if (trace.isEnabled(64))
            trace.debug(sFilename, medium->position.fileName.c_str());
        trace.info(sTime, position.time);
        trace.info(sContentFilterIs, position.contentFilter ? sTrue : sFalse);
        for (int i = 0; i < position.folders.size(); i++) {
            if (i == 0)
                folder.format(sFmt2, position.folders[i].getName(), position.folders[i].getId());
            else
                folder.format(sFmt3, position.folders[i].getName(), position.folders[i].getId());
            path.append(folder);
        }
        if (trace.isEnabled(64))
            trace.debug(sFolderPath, path.c_str());
    }
    m_queries.setMediaPresent(1);
    CHBString sql(sDSGetMedium);
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64((unsigned long long)m_medium->position.mediumId));
    builder.append(CHBVariant64((unsigned long long)m_medium->position.deviceId));
    CHBVariant64 arguments(builder.list());
    m_queries.select(handlerMedium, -1, -1, sql, 0, -1, 0, 0, &arguments, -1);
}
