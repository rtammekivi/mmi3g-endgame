/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN14CDmsStringListC1Ei=0x0806c468 _ZN14CDmsStringListD1Ev=0x0804d4b0 */
#include "CPMMEDSyncListHandling.h"

class CMediaResultSet {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void release();
};

CDMSFacade *connectDatabase(const CHBString &name) __asm__("FUN_08f5b488");

extern const CHBTraceInfo traceRequestList __asm__("d_09cfa318");
extern const CHBTraceInfo traceCountEntries __asm__("d_09cfa300");
extern const CHBTraceInfo traceFinishedTracklist __asm__("d_09cfa2e8");
extern const CHBTraceInfo traceFinishedCounting __asm__("d_09cfa2f4");
extern const CHBTraceInfo traceChangeFolder __asm__("d_09cfa324");
extern const CHBTraceInfo traceSetEnabled __asm__("d_09cfa330");
extern const CHBString tableLibrary __asm__("d_09d76a90");
extern const char sListNotReady[] __asm__("s_09624914");
extern const char sListNoFacade[] __asm__("s_09624970");
extern const char sListRequestPending[] __asm__("s_096249a8");
extern const char sListNoParentFolder[] __asm__("s_096249f0");
extern const char sListQueued[] __asm__("s_09624a30");
extern const char sListRebuildTempTable[] __asm__("s_09624aa4");
extern const char sListRequested[] __asm__("s_09624b38");
extern const char sCountNoFacade[] __asm__("s_09624ba4");
extern const char sCountNoFolder[] __asm__("s_09624bf8");
extern const char sCountQueuedChangeFolder[] __asm__("s_09624c60");
extern const char sCountQueuedRequestList[] __asm__("s_09624ce0");
extern const char sTracklistFinished[] __asm__("s_09624e98");
extern const char sTracklistEmpty[] __asm__("s_09624edc");
extern const char sTracklistNotReady[] __asm__("s_09624f20");
extern const char sTracklistFailed[] __asm__("s_09624f78");
extern const char sTracklistAborted[] __asm__("s_09624fb8");
extern const char sInvalidateCount[] __asm__("s_09624ff4");
extern const char sDeliverCount[] __asm__("s_09625040");
extern const char sCountSetToZero[] __asm__("s_0962507c");
extern const char sCountIsZero[] __asm__("s_096250ec");
extern const char sCountFailed[] __asm__("s_09625168");
extern const char sAssumingEmpty[] __asm__("s_096251a0");
extern const char sCountAborted[] __asm__("s_096251cc");
extern const char sChangePathEmpty[] __asm__("s_09625208");
extern const char sChangeToZero[] __asm__("s_09625250");
extern const char sChangeFolder[] __asm__("s_09625280");
extern const char sChangeNotEnabled[] __asm__("s_096252bc");
extern const char sMme[] __asm__("s_096252f4");
extern const char sDSNotifyLibrary[] __asm__("s_096252f8");
extern const char sNoFacade[] __asm__("s_0962530c");

void CPMMEDSyncListHandling::requestList(const long long &entryID, const int &contentType, const int &index, const int &count)
{
    CHBTrace trace(&traceRequestList);
    bool failed = false;
    if (m_data->controlStatus != 0) {
        trace.error(sListNotReady, m_data->controlStatus);
        failed = true;
    } else if (m_facade == 0) {
        trace.error(sListNoFacade);
        failed = true;
    } else if (m_tracklist.isPending()) {
        trace.error(sListRequestPending);
        m_tracklist.abort();
        failed = true;
    } else if (m_folderPath.count() <= 0) {
        trace.error(sListNoParentFolder);
        failed = true;
    } else {
        const CPlaylist &path = m_folderPath;
        m_tracklist.setRequest(entryID, path.last().m_id, contentType, index, count);
        if (m_countEntries.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sListQueued, (int)entryID, (int)path.last().m_id, index, count, contentType);
            m_listPending = 1;
        } else if (m_countEntries.getResult() == TRANSACTION_FAILED) {
            trace.warning(sListRebuildTempTable, (int)entryID, (int)path.last().m_id, index, count, contentType);
            m_listPending = 1;
            m_countPending = 0;
            m_countEntries.start(m_facade);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sListRequested, (int)entryID, (int)path.last().m_id, index, count, contentType);
            m_tracklist.start(m_facade);
        }
    }
    if (failed)
        m_data->getResponses()->responseError(LIST_ERROR_FAILED);
}

void CPMMEDSyncListHandling::countEntries()
{
    CHBTrace trace(&traceCountEntries);
    m_countPending = 0;
    if (m_facade == 0) {
        trace.error(sCountNoFacade);
    } else if (m_folderPath.count() <= 0) {
        trace.error(sCountNoFolder);
    } else if (m_countEntries.isRunning()) {
        if (trace.isEnabled(64))
            trace.debug(sCountQueuedChangeFolder, folderPath().last().m_id);
        m_countPending = 1;
    } else if (m_tracklist.isPending()) {
        if (trace.isEnabled(64))
            trace.debug(sCountQueuedRequestList, folderPath().last().m_id);
        m_countPending = 1;
    } else {
        m_countEntries.start(m_facade);
    }
}

void CPMMEDSyncListHandling::finishedTracklistTransaction(int result)
{
    CHBTrace trace(&traceFinishedTracklist);
    m_listPending = 0;
    bool failed = false;
    switch (result) {
    case TRANSACTION_SUCCEEDED:
        trace.info(sTracklistFinished);
        if (m_data->active && m_data->controlStatus == 0) {
            if (m_tracklist.getTracks().count() > 0 || m_deliveredCount == 0) {
                CPlaylist tracks(m_tracklist.getTracks());
                m_cache.set(tracks, m_folderPath);
                m_data->getResponses()->responsePlaylist(tracks, m_tracklist.getPosition());
            } else {
                trace.warning(sTracklistEmpty);
                failed = true;
            }
        } else {
            trace.error(sTracklistNotReady, m_data->controlStatus);
            m_data->getResponses()->responseError(LIST_ERROR_FAILED);
        }
        break;
    case TRANSACTION_FAILED:
        trace.warning(sTracklistFailed);
        failed = true;
        break;
    default:
        trace.info(sTracklistAborted);
        m_data->getResponses()->responseError(LIST_ERROR_FAILED);
        break;
    }
    if (failed)
        m_data->getResponses()->responseError(LIST_ERROR_FAILED);
    else
        processPending();
}

void CPMMEDSyncListHandling::finishedCountingTransaction(int result)
{
    CHBTrace trace(&traceFinishedCounting);
    switch (result) {
    case TRANSACTION_SUCCEEDED:
        if (m_folderChanged == 0) {
            m_folderChanged = 1;
            m_data->getResponses()->responseFolderPath(m_countEntries.getFolderPath());
        }
        if (m_countEntries.getCount() != 0) {
            if (m_countEntries.getCount() == m_deliveredCount) {
                if (trace.isEnabled(64))
                    trace.debug(sInvalidateCount, m_countEntries.getCount());
                m_data->getResponses()->responseError(LIST_ERROR_INVALIDATED);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sDeliverCount, m_countEntries.getCount());
            }
            m_data->getResponses()->responseEntriesCount(m_countEntries.getCount());
            m_deliveredCount = m_countEntries.getCount();
        } else if (m_deliveredCount != 0) {
            trace.error(sCountSetToZero, m_countEntries.getCount());
            m_data->getResponses()->responseEntriesCount(0);
        } else {
            trace.error(sCountIsZero, m_countEntries.getCount());
            m_data->getResponses()->responseEntriesCount(0);
        }
        break;
    case TRANSACTION_FAILED:
        trace.warning(sCountFailed);
        if (m_deliveredCount == 0) {
            trace.error(sAssumingEmpty);
            m_data->getResponses()->responseEntriesCount(0);
        }
        break;
    default:
        m_countPending = 0;
        trace.info(sCountAborted);
        break;
    }
    processPending();
}

void CPMMEDSyncListHandling::changeFolder(CPlaylist &path)
{
    CHBTrace trace(&traceChangeFolder);
    bool enabled = m_facade != 0;
    if (enabled) {
        if (path.count() <= 0) {
            trace.error(sChangePathEmpty);
            return;
        }
        if (path.last().m_id == 0) {
            trace.error(sChangeToZero);
            return;
        }
        m_deliveredCount = 0;
        if (m_listPending && !m_tracklist.isPending())
            m_data->getResponses()->responseError(LIST_ERROR_FAILED);
        m_listPending = 0;
        m_countPending = 0;
        m_countEntries.abort();
        m_tracklist.abort();
        m_folderPath = path;
        m_countEntries.setFolderPath(m_folderPath);
        m_folderChanged = 1;
        m_data->getResponses()->responseFolderPath(m_folderPath);
        if (trace.isEnabled(64))
            trace.debug(sChangeFolder, path.last().m_artist.c_str(), path.last().m_title.c_str());
        countEntries();
    } else {
        trace.error(sChangeNotEnabled);
    }
}

void CPMMEDSyncListHandling::setEnabled(int enabled)
{
    CHBTrace trace(&traceSetEnabled);
    if (enabled == 1) {
        m_folderChanged = 0;
        m_facade = connectDatabase(CHBString(sMme));
        if (m_facade) {
            m_createTempTable.start(m_facade);
            CHBString query(sDSNotifyLibrary);
            CDmsStringList tables(1);
            tables.append(tableLibrary);
            if (m_libraryNotification == 0)
                m_libraryNotification = (CMediaResultSet *)m_facade->selectQuery(this, query, 0, -1, tables, 0, 0, -1);
        } else {
            trace.error(sNoFacade);
        }
    } else {
        reset();
        if (m_libraryNotification) {
            m_libraryNotification->release();
            m_libraryNotification = 0;
        }
        if (m_facade)
            m_dropTempTable.start(m_facade);
        if (m_facade) {
            m_facade->disconnect(0, 0);
            m_facade = 0;
        }
    }
}
