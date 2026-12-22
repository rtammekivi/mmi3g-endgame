/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CFolderMediaTablesC1Ei=0x0806c468 _ZN18CFolderMediaTablesD1Ev=0x0804d4b0 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

const char *mediaStoreEventName(int event) __asm__("FUN_08f75a44");

extern const CHBTraceInfo traceMediaStoreUpdate __asm__("d_09cf9f04");
extern const char sMediastoreEvent[] __asm__("s_096116fc");
extern const char sFileToSyncMissing[] __asm__("s_09611734");
extern const char sFirstPassUpdate[] __asm__("s_0961175c");
extern const char sFirstPassAlreadySynced[] __asm__("s_0961177c");
extern const char sMetadataUpdate[] __asm__("s_096117bc");
extern CHBString tableMediastores __asm__("d_09d76ac8");
extern CHBString tablePlaylists __asm__("d_09d76aac");
extern CHBString tableMmelibPlaylistdata __asm__("d_09d76a94");
extern CHBString tableMmelibLibrary __asm__("d_09d76a90");
extern CHBString tableMmelibFolders __asm__("d_09d76a8c");

enum { VALUE_VALID = 2 };

void CPMMEPlayerFolderCtrl::onMediaStoreUpdate(const CMmePlaybackUpdate &update)
{
    CHBTrace trace(&traceMediaStoreUpdate);
    if (update.id() == 0x80000001) {
        int event = m_mediaStore->event();
        int state = m_mediaStore->eventState();
        long long storeID = m_mediaStore->storeID();
        if (state == VALUE_VALID && storeID == (unsigned)m_medium.m_mediaID) {
            CFolderMediaTables tables(5);
            if (trace.isEnabled(64))
                trace.debug(sMediastoreEvent, mediaStoreEventName(event), storeID);
            switch (event) {
            case 0:
            case 8:
                tables.append(tableMmelibPlaylistdata);
                tables.append(tableMmelibLibrary);
                tables.append(tableMmelibFolders);
                tables.append(tablePlaylists);
                tables.append(tableMediastores);
                break;
            case 1:
                tables.append(tableMmelibPlaylistdata);
                tables.append(tableMmelibLibrary);
                tables.append(tableMmelibFolders);
                tables.append(tablePlaylists);
                tables.append(tableMediastores);
                break;
            case 9: {
                int syncState = m_mediaStore->state();
                if (m_mediaStore->busy() != 0 && syncState == VALUE_VALID) {
                    trace.warning(sFileToSyncMissing);
                    m_responses->requestTracksession((unsigned)m_medium.m_mediaID, 1);
                }
                break;
            }
            case 2: {
                const SFolderStoreStatus &status = m_mediaStore->status();
                int syncState = status.m_state;
                if (m_mediaStore->busy() == 0 && syncState == VALUE_VALID) {
                    const SFolderSyncProgress &progress = m_mediaStore->progress();
                    long long timestamp = progress.m_timestamp;
                    int pass = progress.m_pass;
                    m_syncState.m_30 += progress.m_updated;
                    int updateState = status.m_updateState;
                    if (m_syncState.m_30 < progress.m_updated)
                        m_syncState.m_30 = 0xffffffff;
                    m_responses->updateSyncProgress(m_syncState.m_30);
                    if (updateState == VALUE_VALID) {
                        if (pass != 0) {
                            if (m_mediumID == 0) {
                                m_syncState.m_sizeFlags |= 0x80000000;
                                trace.info(sFirstPassUpdate);
                            } else {
                                trace.info(sFirstPassAlreadySynced);
                            }
                            if (pass == 1)
                                m_syncState.m_globalTimestamp = timestamp;
                        } else {
                            m_syncState.m_sizeFlags |= 0x40000000;
                            trace.info(sMetadataUpdate);
                        }
                        if ((m_mediumID == 0 && m_syncState.m_30 > 1) || pass == 0) {
                            tables.append(tableMmelibLibrary);
                            tables.append(tableMmelibFolders);
                            tables.append(tablePlaylists);
                        }
                    }
                }
                break;
            }
            case 3: {
                int syncState = m_mediaStore->state();
                if (m_mediaStore->busy() == 0 && syncState == VALUE_VALID) {
                    long long folderID = lastEntry(m_path).id;
                    if (folderID != 0)
                        m_mediaStore->syncFolder(folderID);
                }
                m_syncState.m_30 = 0;
                break;
            }
            case 5: {
                int syncState = m_mediaStore->state();
                if (m_mediaStore->busy() == 0 && syncState == VALUE_VALID) {
                    m_syncState.m_sizeFlags |= 0x80000000;
                    tables.append(tableMmelibLibrary);
                    tables.append(tableMmelibFolders);
                    tables.append(tablePlaylists);
                    tables.append(tableMediastores);
                    updateMaxTimestamp(m_syncState.m_globalTimestamp);
                    m_syncOptions = 1;
                }
                break;
            }
            case 6: {
                int syncState = m_mediaStore->state();
                if (m_mediaStore->busy() == 0 && syncState == VALUE_VALID) {
                    m_syncState.m_sizeFlags |= 0x40000000;
                    tables.append(tableMmelibLibrary);
                    tables.append(tableMediastores);
                }
                break;
            }
            }
            tablesChanged(tables);
        }
    }
}
