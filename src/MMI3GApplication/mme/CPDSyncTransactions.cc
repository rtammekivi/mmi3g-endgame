/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPDSyncTransactions.h"

extern const CHBTraceInfo traceFullName __asm__("d_09cfa3fc");
extern const CHBTraceInfo traceMetaInfo __asm__("d_09cfa348");
extern const CHBTraceInfo traceRating __asm__("d_09cfa414");
extern const CHBTraceInfo traceTracklist __asm__("d_09cfa378");
extern const CHBTraceInfo traceChangeFolder __asm__("d_09cfa390");
extern const CHBTraceInfo tracePlaybackFolder __asm__("d_09cfa3cc");
extern const CHBTraceInfo traceSelectFolderPath __asm__("d_09cfa3a8");
extern const CHBTraceInfo traceSelectParentFolder __asm__("d_09cfa3b4");
extern const char emptyName[] __asm__("d_09625ad0");
extern const char sFullNameRunning[] __asm__("s_09625a78");
extern const char sDSGetFullPathLib[] __asm__("s_09625ad4");
extern const char sUpdateMetaInfo[] __asm__("s_096262bc");
extern const char sRatingRunning[] __asm__("s_09626630");
extern const char sDSUpdateTrackRating[] __asm__("s_09626678");
extern const char sTracklistRunning[] __asm__("s_096262cc");
extern const char sDSGetEntries[] __asm__("s_0962631c");
extern const char sRequestingTracks[] __asm__("s_09626340");
extern const char sDSGetEntriesEx[] __asm__("s_096263a0");
extern const char sRequestingTracksRelative[] __asm__("s_096263c4");
extern const char sTempTableCleared[] __asm__("s_09626430");
extern const char sDSFillTempTable[] __asm__("s_0962647c");
extern const char sClearNoFacade[] __asm__("s_09626498");
extern const char sClearFailed[] __asm__("s_096264fc");
extern const char sTempTableFilled[] __asm__("s_0962653c");
extern const char sFillNoFacade[] __asm__("s_09626584");
extern const char sFillFailed[] __asm__("s_096265e8");
extern const char sPlaybackFolderRunning[] __asm__("s_09626814");
extern const char sGetFolderPath[] __asm__("s_09626868");
extern const char sDSSelectTrackParentFolder[] __asm__("s_096268a8");
extern const char sGotFolder[] __asm__("s_09626124");
extern const char sFolderNotFound[] __asm__("s_0962614c");
extern const char sWrongSubject[] __asm__("s_09626194");
extern const char sSelectGetFolderFromTrack[] __asm__("s_09626690");
extern const char sTimeUpdateIgnored[] __asm__("s_096266ac");
extern const char sDSSelectFolderPath[] __asm__("s_09626718");
extern const char sFolderPathNoFacade[] __asm__("s_0962672c");
extern const char sEmptyResult[] __asm__("s_09626784");

void CPDSyncFullNameTr::start(CMediaDMSFacade *facade)
{
    CHBTrace trace(&traceFullName);
    if (isBusy()) {
        trace.error(sFullNameRunning);
        return;
    }
    m_fullName = emptyName;
    CHBVariant64 arguments(m_entryID);
    CHBString sql(sDSGetFullPathLib);
    m_query.release();
    m_query.result = facade->selectQuery(listener(), sql, 0, -1, 0, 0, &arguments, -1);
}

void CPDSyncMetaInfoTr::start(CMediaDMSFacade *facade)
{
    CHBTrace trace(&traceMetaInfo);
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64(m_info, 0));
    builder.append(CHBVariant64(m_entryID));
    CHBVariant64 arguments(builder.list());
    m_query.result = (CMediaResultSet *)facade->execute(listener(), CHBString(sUpdateMetaInfo), 0, &arguments, 1);
}

void CPDSyncRatingTr::start(CMediaDMSFacade *facade)
{
    CHBTrace trace(&traceRating);
    if (isBusy()) {
        trace.error(sRatingRunning);
        return;
    }
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64(m_rating));
    builder.append(CHBVariant64(m_entryID));
    CHBVariant64 arguments(builder.list());
    m_query.result = (CMediaResultSet *)facade->execute(listener(), CHBString(sDSUpdateTrackRating), 0, &arguments, 1);
}

void CPDSyncTracklistTr::start(CMediaDMSFacade *facade)
{
    CHBTrace trace(&traceTracklist);
    if (isBusy()) {
        trace.error(sTracklistRunning);
        return;
    }
    CHBString sql;
    m_tracks.clear();
    m_position = 0;
    if (m_entryID == 0) {
        sql = sDSGetEntries;
        if (trace.isEnabled(64))
            trace.debug(sRequestingTracks, m_count, m_folderID, m_index, sql.c_str());
        m_query.release();
        m_query.result = facade->selectQuery(listener(), sql, m_index, m_count, 0, 0, 0, -1);
    } else {
        CHBVariantListBuilder builder(2, 1);
        builder.append(CHBVariant64(m_entryID));
        if (m_contentType == 4)
            builder.append(CHBVariant64(1u));
        else
            builder.append(CHBVariant64(2u));
        CHBVariant64 arguments(builder.list());
        sql = sDSGetEntriesEx;
        if (trace.isEnabled(64))
            trace.debug(sRequestingTracksRelative, m_count, m_folderID, m_index, m_entryID, sql.c_str());
        m_query.release();
        m_query.result = facade->selectQuery(listener(), sql, m_index, m_count, 0, 0, &arguments, -1);
    }
}

void CPDSyncPlaybackFolderTr::start(CMediaDMSFacade *facade)
{
    CHBTrace trace(&tracePlaybackFolder);
    if (isBusy()) {
        trace.error(sPlaybackFolderRunning);
        return;
    }
    m_selectingParent = 1;
    trace.info(sGetFolderPath, m_entryID, m_mediumID);
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64(m_entryID));
    builder.append(CHBVariant64(m_mediumID));
    CHBVariant64 arguments(builder.list());
    CHBString sql(sDSSelectTrackParentFolder);
    m_query.release();
    m_query.result = facade->selectQuery(listener(), sql, 0, -1, 0, 0, &arguments, -1);
}

void CPDSyncPlaybackFolderTr::vcSelectFolderPath(CMediaResultSet *result)
{
    CHBTrace trace(&traceSelectFolderPath);
    if ((result == m_query.result) & (result != 0)) {
        m_path.clear();
        if (result->rowCount()) {
            for (unsigned i = 0; i < (unsigned)result->rowCount(); i++) {
                CMediaRow row;
                CHBVariant64 value;
                CPlaylistEntry folder;
                result->row(i, row);
                value = row.get(0);
                folder.id = value.toInt64();
                value = row.get(1);
                folder.name = value.toString();
                m_owner->fixTitle(folder.name);
                value = row.get(2);
                splitDisplayName(value.toString(), folder.displayName);
                folder.type = 4;
                folder.m_20 = 0;
                folder.flags = 0;
                m_path.append(folder);
                trace.info(sGotFolder, folder.id);
            }
            finished(TRANSACTION_SUCCEEDED);
        } else {
            trace.warning(sFolderNotFound, m_entryID, m_mediumID);
            finished(TRANSACTION_FAILED);
        }
    } else {
        trace.error(sWrongSubject);
    }
}

void CPDSyncPlaybackFolderTr::vcSelectTrackParentFolder(CMediaResultSet *result)
{
    CHBTrace trace(&traceSelectParentFolder);
    if ((m_query.result == result) & (result != 0)) {
        trace.info(sSelectGetFolderFromTrack);
        m_selectingParent = 0;
        if (result->rowCount()) {
            CMediaRow row;
            CHBVariant64 value;
            result->row(0, row);
            if (row.get(5).toInt64() == 5) {
                trace.info(sTimeUpdateIgnored);
                finished(TRANSACTION_FAILED);
                return;
            }
            value = row.get(1);
            unsigned long long folderID = value.toInt64();
            value = row.get(2);
            long long mediumID = value.toInt64();
            value = row.get(3);
            m_title = value.toString();
            m_owner->fixTitle(m_title);
            value = row.get(4);
            m_offset = value.toInt64();
            value = row.get(6);
            CHBString path = value.toString();
            if (m_path.size() > 0 && folderID == m_path.lastEntry().id) {
                finished(TRANSACTION_SUCCEEDED);
            } else {
                CHBVariantListBuilder builder(2, 1);
                builder.append(CHBVariant64(path, 0));
                builder.append(CHBVariant64(mediumID));
                CHBVariant64 arguments(builder.list());
                CHBString sql(sDSSelectFolderPath);
                if (getFacade()) {
                    m_query.release();
                    m_query.result = getFacade()->selectQuery(listener(), sql, 0, -1, 0, 0, &arguments, -1);
                } else {
                    trace.error(sFolderPathNoFacade);
                    finished(TRANSACTION_FAILED);
                }
            }
        } else {
            trace.warning(sEmptyResult);
            finished(TRANSACTION_FAILED);
        }
    } else {
        trace.error(sWrongSubject);
    }
}

void CPDSyncChangeFolderTr::onExecuted(CMediaResultSet *result, const int &error)
{
    CHBTrace trace(&traceChangeFolder);
    if (result == 0)
        return;
    if (result == m_clearHandle) {
        m_clearHandle = 0;
        if (error == 0) {
            if (trace.isEnabled(64))
                trace.debug(sTempTableCleared, m_path.lastEntry().id);
            if (getFacade()) {
                CHBVariantListBuilder builder(2, 1);
                builder.append(CHBVariant64(m_path.lastEntry().id));
                CHBVariant64 arguments(builder.list());
                m_fillHandle = (CMediaResultSet *)getFacade()->execute(listener(), CHBString(sDSFillTempTable), 0, &arguments, 1);
            } else {
                trace.error(sClearNoFacade);
                finished(TRANSACTION_FAILED);
            }
        } else {
            trace.error(sClearFailed, error);
            finished(TRANSACTION_FAILED);
        }
    } else if (result == m_fillHandle) {
        m_fillHandle = 0;
        if (error == 0) {
            if (getFacade()) {
                m_count = getFacade()->affectedRows() >= 0 ? getFacade()->affectedRows() : 0;
                if (trace.isEnabled(64))
                    trace.debug(sTempTableFilled, m_path.lastEntry().id, m_count);
                finished(TRANSACTION_SUCCEEDED);
            } else {
                trace.error(sFillNoFacade);
                finished(TRANSACTION_FAILED);
            }
        } else {
            trace.error(sFillFailed, error);
            finished(TRANSACTION_FAILED);
        }
    }
}
