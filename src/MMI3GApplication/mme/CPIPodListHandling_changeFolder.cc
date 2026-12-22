/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CPIPodListHandling.h"

extern const CHBTraceInfo traceChangeFolder __asm__("d_09cf898c");
extern const char msgDisabled[] __asm__("s_095f37fc");
extern const char msgNotReady[] __asm__("s_095f3834");
extern const char msgEmptyPath[] __asm__("s_095f3884");
extern const char msgFolderZero[] __asm__("s_095f38b0");
extern const char msgNoSession[] __asm__("s_095f38d8");
extern const char msgRequest[] __asm__("s_095f3914");
extern const char msgListPending[] __asm__("s_095f395c");
extern const char msgListQueued[] __asm__("s_095f39d4");
extern const char msgBusy[] __asm__("s_095f3a58");

void CPIPodFolderList::requestChangeFolder(CPFolderPath &path)
{
    CHBTrace trace(&traceChangeFolder);
    CHBString name;
    if (!m_data->m_isEnabled) {
        trace.error(msgDisabled);
        return;
    }
    if (m_data->m_notReady) {
        trace.error(msgNotReady, m_data->m_notReady);
        return;
    }
    if (path.count() <= 0) {
        trace.error(msgEmptyPath);
        return;
    }
    if (path.last().m_id == 0) {
        trace.error(msgFolderZero);
        return;
    }
    if (!m_data->m_session) {
        trace.error(msgNoSession);
        return;
    }
    switch (m_folderState) {
    case FOLDER_STATE_NONE:
    case FOLDER_STATE_ESTABLISHED: {
        m_isUninitialized = 0;
        m_folderState = FOLDER_STATE_CHANGING;
        m_requestedPath = path;
        getFolderPathName(path, name);
        if (trace.isEnabled(64))
            trace.debug(msgRequest, m_folderState, m_listState, path.last().m_id, path.last().m_title.c_str(),
                        name.c_str());
        switch (m_listState) {
        case LIST_STATE_REQUESTED:
            m_responses->responseError(0x80000000);
            m_listState = LIST_STATE_WAITING;
            trace.info(msgListPending);
            break;
        case LIST_STATE_QUEUED:
            trace.info(msgListQueued);
            m_listState = LIST_STATE_WAITING;
            break;
        }
        int session = m_data->m_session;
        m_explorer->enterFolder(this, session, name, 0);
        break;
    }
    default:
        trace.warning(msgBusy, m_folderState, path.last().m_name.c_str());
        break;
    }
}
