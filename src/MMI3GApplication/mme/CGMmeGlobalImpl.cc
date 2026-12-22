/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 _ZTV15CGMmeGlobalImpl=0x094fe004 _ZN7CGMmeIfC1EP15CGMmeGlobalImpl=0x083e598c _ZN13CEncodingListC1Ev=0x080642b0 d_09a31390=0x09a31390 _ZN12CHBByteArrayC1Ev=0x08c7a850 _ZN11CSyncIdListC1Ev=0x08073e7c _ZN15CGMmeGlobalImplC1EP12CGMmeDevCtrlP7CMmeApi=0x083e4674 */
#include "CGMmeGlobalImpl.h"

enum { ERROR_MME = 5, ERROR_SYNC = 6 };

extern const CHBTraceInfo globalTrace __asm__("d_09cda7a4");
extern const int noSyncId __asm__("d_094fe014");
extern const unsigned long long noMediaId __asm__("d_094fe020");
extern const CMediaStoreChange noChange __asm__("d_0993392c");
extern const char sSyncError[] __asm__("s_094fe038");
extern const char sNoError[] __asm__("s_094fe07c");

CGMmeGlobalImpl::CGMmeGlobalImpl(CGMmeDevCtrl *devCtrl, CMmeApi *api)
    : m_devCtrl(devCtrl), m_api(api), m_if(this), m_regionCode(-1)
{
}

int CGMmeGlobalImpl::mediaStoreEvent(const int &type)
{
    int result = 15;
    switch (type) {
    case 31:
        result = 3;
        break;
    case 19:
        result = 4;
        break;
    case 13:
        result = 5;
        break;
    case 32:
        result = 6;
        break;
    case 33:
        result = 7;
        break;
    case 14:
        result = 8;
        break;
    case 29:
        result = 9;
        break;
    case 30:
        result = 10;
        break;
    case 15:
        result = 2;
        break;
    case 34:
        result = 11;
        break;
    case 49:
        result = 12;
        break;
    case 52:
        result = 13;
        break;
    case 51:
        result = 14;
        break;
    }
    return result;
}

int CGMmeGlobalImpl::syncFolderEvent(const int &type)
{
    int result = 3;
    switch (type) {
    case 46:
        result = 0;
        break;
    case 47:
        result = 1;
        break;
    case 48:
        result = 2;
        break;
    }
    return result;
}

void CGMmeGlobalImpl::onStateEvent(const CMmeEventMessage &message)
{
    CMmeStateData state = message.event().m_state;
    if ((state.m_oldState == 0 && (state.m_newState == 2 || state.m_newState == 3)) ||
        (state.m_oldState == 1 && state.m_newState == 3) || (state.m_oldState == 1 && state.m_newState == 2))
        m_if.notifyMediaStoreEvent(0, state.m_mediaId, noSyncId, state.m_slotType, state.m_storageType, noChange);
    else if ((state.m_oldState == 3 && (state.m_newState == 0 || state.m_newState == 1)) ||
             (state.m_oldState == 2 && state.m_newState == 1) || (state.m_oldState == 2 && state.m_newState == 0))
        m_if.notifyMediaStoreEvent(1, state.m_mediaId, noSyncId, state.m_slotType, state.m_storageType, noChange);
}

void CGMmeGlobalImpl::onSyncError(const CMmeSyncErrorData &error)
{
    CHBTrace trace(&globalTrace);
    trace.info(sSyncError, error.m_type, error.m_mediaId, error.m_syncId, error.m_param);
    int reason = 0;
    long long mediaId = error.m_mediaId;
    switch (error.m_type) {
    case 0:
        trace.info(sNoError);
        break;
    case 1:
        reason = 16;
        break;
    case 2:
        reason = 18;
        break;
    case 4:
        reason = 2;
        break;
    case 7:
        reason = 36;
        break;
    }
    if (error.m_type != 5)
        m_if.notifyError(ERROR_SYNC, reason, mediaId);
}

void CGMmeGlobalImpl::onEvent(const CMmeEventMessage &message)
{
    const CMmeEvent &event = message.event();
    switch (event.type()) {
    case 40:
        onStateEvent(message);
        break;
    case 13:
    case 14:
    case 15:
    case 19:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 49: {
        const CMmeStoreData &store = message.event().m_store;
        if (!store.m_syncId || m_syncIds.indexOf(message.event().m_store.m_syncId) != -1) {
            m_if.notifyMediaStoreEvent(mediaStoreEvent(event.type()), store.m_mediaId,
                                       message.event().m_store.m_syncId, 0, 0, store.m_change);
            updateSyncStates(message.event().states().m_entries, event.stateCount());
        }
        if (store.m_syncId && (event.type() == 14 || event.type() == 29))
            m_syncIds.removeItem(store.m_syncId);
        break;
    }
    case 46:
    case 47:
    case 48: {
        CMmeFolderData folder = message.event().m_folder;
        m_if.notifySyncFolderData(syncFolderEvent(event.type()), folder.m_mediaId, folder.m_folderId, folder.m_pass,
                                  folder.m_files, folder.m_folders);
        break;
    }
    case 51:
    case 52:
        m_if.notifyMediaStoreEvent(mediaStoreEvent(message.event().type()), noMediaId, noSyncId, 0, 0, noChange);
        break;
    case 23:
        onSyncError(message.event().m_syncError);
        break;
    }
}
