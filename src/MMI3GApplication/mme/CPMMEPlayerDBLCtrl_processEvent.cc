/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEBaseDBLCtrl.h"
#include "CPMediaListCtrl.h"

const char *mediastoreEventText(int event) __asm__("FUN_08f75a44");

extern const CHBTraceInfo traceProcessEvent __asm__("d_09cf9930");
extern const char sMediaIDUnknown[] __asm__("s_09607b54");
extern const char sFacadeInvalid[] __asm__("s_09607b94");
extern const char sIgnoringOtherEvents[] __asm__("s_09607be4");
extern const char sEventInvalid[] __asm__("s_09607c38");
extern const char sSyncStateInvalid[] __asm__("s_09607c88");
extern const char sSyncIDInvalid[] __asm__("s_09607ccc");
extern const char sMediastoreEvent[] __asm__("s_09607d0c");
extern const char sFilesyncWhileDeactivated[] __asm__("s_09607d50");
extern const char sFileIdInvalid[] __asm__("s_09607da0");
extern const char sUsingShortcut[] __asm__("s_09607dec");
extern const char sForceSkipRootFolder[] __asm__("s_09607e2c");
extern const char sIgnoreForDirectedSync[] __asm__("s_09607e64");
extern const char sIgnoreForCompleteSync[] __asm__("s_09607eb0");

class CPMMEPlayerDBLCtrl {
public:
    void processEvent(const SPlayerModelEvent *modelEvent) __asm__("FUN_087ac8d0");
    void updateTables(int mediumID, int force) __asm__("FUN_087ac3a0");
    void requestFolderPathForFile(unsigned long long fileId, int rootMode) __asm__("FUN_087d4c34");
    void skipRootFolder(int rootView, int backwards) __asm__("FUN_087d2414");

private:
    int m_0[10];
    CMediaDMSFacade *m_dmsFacade;
    SMediastoreModel *m_mediastore;
    CPMMEPlayer *m_player;
    CPMMEDBLListener *m_listener;
    int m_56[(0xf4 - 56) / 4];
    int m_rootMode;
    int m_active;
    unsigned long long m_deviceID;
    unsigned long long m_mediumID;
    int m_10c[(0x164 - 0x10c) / 4];
    int m_mode;
    int m_168[(0x1fc - 0x168) / 4];
    struct SSync {
        int m_0[2];
        int isUpdateNeeded;
        int isUpdateForced;
        int isUpdating;
        int isQueryPending;
    } m_sync;
};

void CPMMEPlayerDBLCtrl::processEvent(const SPlayerModelEvent *modelEvent)
{
    CHBTrace trace(&traceProcessEvent);
    if (m_mediumID == 0) {
        trace.info(sMediaIDUnknown);
        return;
    }
    if (m_dmsFacade == 0) {
        trace.info(sFacadeInvalid, m_mode);
        return;
    }
    if (modelEvent->id != 0x80000001) {
        trace.info(sIgnoringOtherEvents);
        return;
    }
    int msidState = m_mediastore->syncState;
    unsigned long long msid = m_mediastore->getEventMsid();
    if (msidState != 2) {
        trace.info(sEventInvalid);
        return;
    }
    if (msid != m_mediumID) {
        return;
    }
    int eventState = m_mediastore->isSyncStateValid;
    int event = m_mediastore->getEvent();
    if (eventState != 2) {
        trace.info(sSyncStateInvalid);
        return;
    }
    int syncIDState = m_mediastore->isEventValid;
    int syncID = m_mediastore->getEventSyncId();
    if (syncIDState != 2) {
        trace.info(sSyncIDInvalid);
        return;
    }
    int force = 0;
    bool update = false;
    if (trace.isEnabled(64)) {
        trace.debug(sMediastoreEvent, mediastoreEventText(event), syncID);
    }
    if (syncID != 0) {
        if (m_active == 0) {
            trace.warning(sFilesyncWhileDeactivated);
            return;
        }
        switch (event) {
        case 9:
            m_sync.isUpdateForced = 1;
            m_listener->onSyncForced(msid, 1);
            break;
        case 4: {
            int fileIdState = m_mediastore->isSyncValid;
            unsigned long long fileId = m_mediastore->getSync().fileId;
            if (fileIdState != 2) {
                trace.info(sFileIdInvalid);
                fileId = 0;
            }
            if (fileId != 0) {
                trace.info(sUsingShortcut, fileId);
                requestFolderPathForFile(fileId, m_rootMode);
            } else {
                trace.info(sForceSkipRootFolder);
                skipRootFolder(m_rootMode, 0);
            }
            force = 1;
            update = true;
            break;
        }
        case 8:
            m_player->setActiveMedia(m_deviceID, 1, m_mediumID, 0, 0);
            break;
        case 2:
            break;
        default:
            trace.info(sIgnoreForDirectedSync);
            break;
        }
    } else {
        switch (event) {
        case 8:
            m_sync.isUpdateNeeded = 0;
            m_sync.isUpdateForced = 0;
            update = true;
            break;
        case 4:
        case 5:
        case 6:
            if (m_sync.isUpdateNeeded != 0 && m_sync.isQueryPending == 0) {
                update = true;
            }
            break;
        case 3:
            break;
        default:
            trace.info(sIgnoreForCompleteSync);
            break;
        }
    }
    if (update) {
        updateTables(-1, force);
    }
}
