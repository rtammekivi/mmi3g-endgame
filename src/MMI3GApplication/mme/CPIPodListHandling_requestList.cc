/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodListHandling.h"
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceRequestList __asm__("d_09cf8968");
extern const char msgDisabled[] __asm__("s_095f33bc");
extern const char msgNotReady[] __asm__("s_095f33f4");
extern const char msgNotEstablished[] __asm__("s_095f3444");
extern const char msgNoSession[] __asm__("s_095f3490");
extern const char nameEngine[] __asm__("s_095f34d8");
extern const char nameFolder[] __asm__("s_095f34e8");
extern const char msgEmpty[] __asm__("s_095f34f0");
extern const char msgCorrecting[] __asm__("s_095f3528");
extern const char msgBadIndex[] __asm__("s_095f3598");
extern const char msgRequest[] __asm__("s_095f35f4");
extern const char msgRequesting[] __asm__("s_095f367c");
extern const char msgAlreadyRequesting[] __asm__("s_095f36c4");
extern const char msgWaiting[] __asm__("s_095f3704");
extern const char msgQueuing[] __asm__("s_095f3774");
extern const unsigned listMetadata __asm__("d_095f43dc");

void CPIPodFolderList::requestList(const long long &entryID, int, const unsigned &index, const int &count)
{
    CHBTrace trace(&traceRequestList);
    if (!m_data->m_isEnabled) {
        trace.error(msgDisabled);
        m_responses->responseError(0x80000000);
        return;
    }
    if (m_data->m_notReady) {
        trace.error(msgNotReady, m_data->m_notReady);
        m_responses->responseError(0x80000000);
        return;
    }
    if (m_folderState != FOLDER_STATE_ESTABLISHED) {
        trace.error(msgNotEstablished, m_folderState, m_listState);
        m_responses->responseError(0x80000000);
        return;
    }
    if (!m_data->m_session) {
        trace.error(msgNoSession, m_folderState, m_listState);
        m_responses->responseError(0x80000000);
        return;
    }
    unsigned listSize = isPlaybackFolder() ? m_playbackCount : m_browseCount;
    if (listSize == 0) {
        trace.warning(msgEmpty, m_folderState, m_listState, isPlaybackFolder() ? nameEngine : nameFolder);
        CPFolderPath empty;
        m_responses->responsePlaylist((const CPlaylist &)empty, 0);
        return;
    }
    if (listSize != (unsigned)m_publishedCount) {
        trace.warning(msgCorrecting, m_folderState, m_listState, listSize, m_publishedCount);
        publishEntryCount(listSize);
        m_responses->responseError(0x80000000);
        return;
    }
    int kind = 0;
    int folder = 0;
    int offset = 0;
    unsigned first;
    int length;
    if (entryID == 0) {
        first = index;
        length = count;
        if (first > listSize) {
            trace.error(msgBadIndex, m_folderState, m_listState, first, listSize);
            m_responses->responseError(0x80000000);
            return;
        }
        if (first + length > listSize)
            length = listSize - first;
    } else {
        m_data->m_mapper.split(entryID, offset, folder, kind);
        int end = offset + index + count;
        int start = offset + index - count;
        if (end >= (int)listSize)
            end = listSize - 1;
        if (start >= 0) {
            length = end - start + 1;
            first = start;
        } else {
            first = 0;
            length = end + 1;
        }
    }
    trace.info(msgRequest, entryID, index, count, offset, listSize, first, length);
    switch (m_listState) {
    case LIST_STATE_READY:
        m_listState = LIST_STATE_REQUESTED;
        m_firstEntry = first;
        m_entryCount = length;
        m_isPlaybackList = isPlaybackFolder();
        trace.info(msgRequesting, m_isPlaybackList ? nameEngine : nameFolder);
        if (m_isPlaybackList == 1) {
            m_player->list(playerListener(), m_firstEntry + 1, m_entryCount, listMetadata);
        } else {
            int session = m_data->m_session;
            m_explorer->requestEntries(this, session, m_firstEntry + 1, m_entryCount, &listMetadata);
        }
        break;
    case LIST_STATE_REQUESTED:
        trace.error(msgAlreadyRequesting);
        m_responses->responseError(0x80000000);
        break;
    case LIST_STATE_WAITING:
        trace.info(msgWaiting);
        m_firstEntry = first;
        m_entryCount = length;
        m_listState = LIST_STATE_QUEUED;
        m_responses->responseError(0x80000000);
        break;
    default:
        trace.info(msgQueuing);
        m_firstEntry = first;
        m_entryCount = length;
        m_listState = LIST_STATE_QUEUED;
        m_responses->responseError(0x80000000);
        break;
    }
}
