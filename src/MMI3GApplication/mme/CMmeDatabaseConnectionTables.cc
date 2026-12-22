/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZplRK9CHBStringS1_=0x0806a180 _ZN14CDmsStringListC1Ev=0x080642b0 _ZN14CDmsStringListD1Ev=0x0804d4b0 d_09a31390=0x09a31390 memcpy=0x08049910 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CMmeDatabaseConnection.h"

extern const CHBTraceInfo traceDatabase __asm__("d_09cda778");
extern const CHBString dmsServiceName __asm__("d_09d76acc");
extern const CHBString tableTracksessions __asm__("d_09d76ac0");
extern const char sRenderers[] __asm__("s_094fd914");
extern const CHBString tableEncodeFormats __asm__("d_09d76ab8");
extern const CHBString tableLanguages __asm__("d_09d76aa4");
extern const CHBString tableMediaStates __asm__("d_09d76ab4");
extern const CHBString tableTracksessionView __asm__("d_09d76a9c");
extern const CHBString tableCopyQueue __asm__("d_09d76abc");
extern const CHBString tableZones __asm__("d_09d76ab0");
extern const char sZoneOutputs[] __asm__("s_094fd920");
extern const CHBString tableOutputDevices __asm__("d_09d76aa8");
extern const CHBString tableSlots __asm__("d_09d76ac4");
extern const CHBString tablePlaylists __asm__("d_09d76aac");
extern const CHBString tableMediastores __asm__("d_09d76ac8");
extern const CHBString tableBookmarks __asm__("d_09d76aa0");
extern const CHBString tablePlaylistData __asm__("d_09d76a98");
extern const CHBString tableLibraryPlaylistData __asm__("d_09d76a94");
extern const CHBString tableFolders __asm__("d_09d76a8c");
extern const CHBString tableLibrary __asm__("d_09d76a90");
extern const CHBString tableGenres __asm__("d_09d76a88");
extern const CHBString tableArtists __asm__("d_09d76a84");
extern const CHBString tableAlbums __asm__("d_09d76a80");
extern const CHBString tableConductors __asm__("d_09d76a7c");
extern const CHBString tableSoloists __asm__("d_09d76a78");
extern const CHBString tableComposers __asm__("d_09d76a74");
extern const CHBString tableCategories __asm__("d_09d76a70");
extern const CHBString tableLibraryLanguages __asm__("d_09d76a6c");
extern const CHBString tableEnsembles __asm__("d_09d76a68");
extern const CHBString tableOpus __asm__("d_09d76a64");
extern const CHBString tableLibraryA5c __asm__("d_09d76a5c");
extern const CHBString tableLibraryA60 __asm__("d_09d76a60");
extern const char sCustomMediastores[] __asm__("s_094fd92c");
extern const char sCustomPlaylistData[] __asm__("s_094fd948");
extern const char sCustomLibrary[] __asm__("s_094fd964");
extern const char sFirstActivation[] __asm__("s_094fd97c");
extern const char sTable[] __asm__("s_094fd99c");
extern const char sNotReady[] __asm__("s_094fdab8");
extern const int syncPassFiles __asm__("d_0993395c");
extern const int syncPassMetadata __asm__("d_09933958");
extern const int syncPassPlaylists __asm__("d_09933954");

CDmsAdminService *getDmsAdminService(const CHBString &name) __asm__("FUN_08f5b488");

static inline int currentPass(CMmeSyncStatusList states, unsigned count, unsigned long long mediaId)
{
    int pass = 0;
    for (unsigned i = 0; i < count; i++) {
        if (states.m_entries[i].m_mediaId == mediaId) {
            pass = states.m_entries[i].m_currentPass;
            break;
        }
    }
    return pass;
}

void CMmeDatabaseConnection::activateTables()
{
    CHBTrace trace(&traceDatabase);
    CDmsStringList tables;
    tables.append(tableTracksessions);
    tables.append(sRenderers);
    tables.append(tableEncodeFormats);
    tables.append(tableLanguages);
    tables.append(tableMediaStates);
    tables.append(tableTracksessionView);
    tables.append(tableCopyQueue);
    tables.append(tableZones);
    tables.append(sZoneOutputs);
    tables.append(tableOutputDevices);
    tables.append(tableSlots);
    tables.append(tablePlaylists);
    tables.append(tableMediastores);
    tables.append(tableBookmarks);
    tables.append(tablePlaylistData);
    tables.append(tableLibraryPlaylistData);
    tables.append(tableFolders);
    tables.append(tableLibrary);
    tables.append(tableGenres);
    tables.append(tableArtists);
    tables.append(tableAlbums);
    tables.append(tableConductors);
    tables.append(tableSoloists);
    tables.append(tableComposers);
    tables.append(tableCategories);
    tables.append(tableLibraryLanguages);
    tables.append(tableEnsembles);
    tables.append(tableOpus);
    tables.append(tableLibraryA5c);
    tables.append(tableLibraryA60);
    if (m_devCtrl->config()->m_customSection.length()) {
        tables.append(sCustomMediastores);
        tables.append(sCustomPlaylistData);
        tables.append(sCustomLibrary);
    }
    if (tables.count() > 0) {
        if (!m_service)
            m_service = getDmsAdminService(dmsServiceName);
        trace.info(sFirstActivation);
        for (int i = 0; i < tables.count(); i++)
            trace.info(sTable, tables[i].c_str());
        m_service->updateTables(tables, 4, CHBString(), 0, 0);
    }
}

void CMmeDatabaseConnection::onEvent(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceDatabase);
    if (m_state != CONNECTED) {
        trace.warning(sNotReady);
        return;
    }
    CDmsStringList tables;
    const CMmeEvent &event = message.event();
    switch (event.type()) {
    case 30:
    case 31:
    case 40:
        tables.append(tableMediastores);
        tables.append(tableSlots);
        break;
    case 29:
        tables.append(tableMediastores);
        break;
    case 19:
        tables.append(tableLibrary);
        tables.append(tableFolders);
        break;
    case 13:
    case 32:
        tables.append(tableLibrary);
        tables.append(tableFolders);
        tables.append(tablePlaylists);
        tables.append(tableMediastores);
        break;
    case 14:
        tables.append(tableLibrary);
        tables.append(tableFolders);
        tables.append(tablePlaylists);
        tables.append(tableLibraryPlaylistData);
        tables.append(tableMediastores);
        break;
    case 15: {
        int pass = currentPass(message.event().states(), event.stateCount(), event.m_store.m_mediaId);
        if (syncPassFiles == pass) {
            tables.append(tableLibrary);
            tables.append(tableFolders);
            tables.append(tablePlaylists);
        }
        if (syncPassMetadata == pass) {
            tables.append(tableLibrary);
            tables.append(tableFolders);
            tables.append(tablePlaylists);
            tables.append(tableLibraryPlaylistData);
        }
        if (syncPassPlaylists == pass) {
            tables.append(tablePlaylists);
            tables.append(tableLibraryPlaylistData);
        }
        break;
    }
    }
    if (tables.count() > 0)
        notifyTablesChanged(tables);
}
