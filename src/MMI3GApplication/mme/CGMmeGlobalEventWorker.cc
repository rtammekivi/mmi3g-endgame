/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN16CGMmeEventThreadC2ERK9CHBStringS2_ii=0x08f95000 _ZN22CGMmeGlobalEventWorkerC1EP12CGMmeDevCtrlRK9CHBString=0x083e34b8 _ZTV22CGMmeGlobalEventWorker=0x094fdb94 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventC1EiRK13CMmeStoreDataRK18CMmeSyncStatusListj=0x083e31f0 _ZN9CMmeEventC1EiRK14CMmeFolderData=0x083e3350 _ZN9CMmeEventC1ERK13CMmeStateData=0x083e3240 _ZN9CMmeEventC1ERK17CMmeSyncErrorData=0x083e32c8 _ZN9CMmeEventD1Ev=0x083e33e8 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CGMmeGlobalEventWorker.h"

extern const CHBTraceInfo traceWorker __asm__("d_09cda78c");
extern const CMmeStoreData noStoreData __asm__("d_094fdb54");
extern const char sGlobalEvent[] __asm__("s_094fdbcc");
extern const char sFolderEvent[] __asm__("s_094fdbd8");
extern const char sLicensingEvent[] __asm__("s_094fdc40");
extern const char sStoreEvent[] __asm__("s_094fdc8c");
extern const char sEvent[] __asm__("s_094fdd08");
extern const char sStateEvent[] __asm__("s_094fdd40");

const char *eventTypeName(int type) __asm__("FUN_08f9c55c");
const char *mediaStoreStateName(int state) __asm__("FUN_08f9c8c8");

CGMmeGlobalEventWorker::CGMmeGlobalEventWorker(CGMmeDevCtrl *devCtrl, const CHBString &path)
    : CGMmeEventThread(path, sGlobalEvent, devCtrl->config()->mmePriority(), 0), m_devCtrl(devCtrl), m_140(0),
      m_144(0), m_148(0), m_152(0), m_156(0)
{
}

void CGMmeGlobalEventWorker::onSyncError(const CMmeGlobalMsg &msg)
{
    CMmeSyncErrorData error;
    error.m_type = msg.m_syncError.m_type;
    error.m_mediaId = msg.m_syncError.m_mediaId;
    error.m_syncId = msg.m_syncError.m_syncId;
    error.m_param = msg.m_syncError.m_param;
    post(CMmeEvent(error));
}

void CGMmeGlobalEventWorker::onFolderEvent(const CMmeGlobalMsg &msg)
{
    CHBTrace trace(&traceWorker);
    int type = msg.m_type;
    CMmeFolderData folder = msg.m_folder;
    post(CMmeEvent(type, folder));
    trace.info(sFolderEvent, eventTypeName(type), msg.m_folder.m_mediaId, msg.m_folder.m_folderId,
               msg.m_folder.m_pass, msg.m_folder.m_files, msg.m_folder.m_folders);
}

void CGMmeGlobalEventWorker::onStoreEvent(const CMmeGlobalMsg &msg)
{
    CHBTrace trace(&traceWorker);
    int type = msg.m_type;
    CMmeSyncStatusList states;
    unsigned stateCount = 0;
    int result = m_api.getSyncStatus(states.m_entries, &stateCount);
    if (!result) {
        CMmeStoreData store = noStoreData;
        if (type == 19) {
            store.m_mediaId = msg.m_fileSync.m_mediaId;
            store.m_change.m_fileId = msg.m_fileSync.m_fileId;
            store.m_change.m_timestamp = msg.m_fileSync.m_timestamp;
            store.m_syncId = msg.m_fileSync.m_syncId;
        } else if (type == 15) {
            store.m_mediaId = msg.m_storeSync.m_mediaId;
            store.m_syncId = msg.m_storeSync.m_syncId;
            store.m_change.m_addedFiles = msg.m_storeSync.m_addedFiles;
            store.m_change.m_addedFolders = msg.m_storeSync.m_addedFolders;
            store.m_change.m_flags = msg.m_storeSync.m_flags;
            store.m_change.m_timestamp = msg.m_storeSync.m_timestamp;
        } else if (type == 30) {
            store.m_mediaId = msg.m_data;
        } else if (type == 49) {
            store.m_mediaId = msg.m_licensing.m_mediaId;
            store.m_syncId = msg.m_licensing.m_fileId;
            trace.info(sLicensingEvent, eventTypeName(type), msg.m_licensing.m_mediaId, msg.m_licensing.m_fileId);
        } else {
            store.m_mediaId = msg.m_store.m_mediaId;
            store.m_syncId = msg.m_store.m_syncId;
        }
        post(CMmeEvent(type, store, states, stateCount));
        trace.info(sStoreEvent, eventTypeName(type), store.m_mediaId, store.m_syncId, store.m_change.m_fileId,
                   store.m_change.m_addedFiles, store.m_change.m_addedFolders, store.m_change.m_flags,
                   store.m_change.m_timestamp);
    } else {
        checkResult(result);
    }
}

void CGMmeGlobalEventWorker::processEvent(const CMmeGlobalMsg &msg)
{
    CHBTrace trace(&traceWorker);
    int type = msg.m_type;
    trace.info(sEvent, eventTypeName(type), type, msg.m_data);
    switch (type) {
    case 22: {
        CMmeEvent event(type, msg.m_data);
        post(event);
        break;
    }
    case 23:
        onSyncError(msg);
        break;
    case 24:
        onCopyError(msg);
        break;
    case 6:
    case 25:
    case 26:
        onCopyEvent(msg);
        break;
    case 27:
    case 28: {
        CMmeEvent event(type, msg.m_data);
        post(event);
        break;
    }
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
    case 49:
        onStoreEvent(msg);
        break;
    case 46:
    case 47:
    case 48:
        onFolderEvent(msg);
        break;
    case 40: {
        CMmeStateData state;
        state.m_mediaId = msg.m_state.m_mediaId;
        state.m_oldState = msg.m_state.m_oldState;
        state.m_newState = msg.m_state.m_newState;
        state.m_slotType = msg.m_state.m_slotType;
        state.m_storageType = msg.m_state.m_storageType;
        post(CMmeEvent(state));
        trace.info(sStateEvent, eventTypeName(type), type, msg.m_data, state.m_mediaId,
                   mediaStoreStateName(state.m_oldState), mediaStoreStateName(state.m_newState),
                   msg.m_state.m_oldState);
        break;
    }
    case 17:
    case 18:
    case 51:
    case 52: {
        CMmeEvent event(type, 0);
        post(event);
        break;
    }
    }
}
