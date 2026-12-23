/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CPMMEPlayerFolderCtrlC1EP16CFolderResponsesRK17CFolderTempTablesiiPKc=0x087c1210 _ZN21CPMMEPlayerFolderCtrlC2EP16CFolderResponsesRK17CFolderTempTablesiiPKc=0x087c1614 _ZN14CFolderSubCtrlC2Ev=0x0878a3f0 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN15CFolderModeCtrlC1EP21CPMMEPlayerFolderCtrli=0x087bd2f4 _ZN16CFolderMediumKeyC1Ev=0x091825b2 _ZN16CFolderPathQueryC1EP17CMediaDMSListenerRK9CHBStringS4_=0x087db538 _ZN16CFolderSelectionC1Ei=0x087bcfa0 _ZN16CFolderTrackPathC1Ev=0x087b9ba8 _ZN17CFolderCountQueryC1EP21CPMMEPlayerFolderCtrlRK9CHBStringS4_=0x087d8a88 _ZN17CFolderDetailInfoC1Ev=0x087b7858 _ZN17CFolderEntryCacheC1Ev=0x087b780c _ZN17CFolderQueryQueueC1Ev=0x087b77e8 _ZN17CFolderScopeQueryC1EP17CMediaDMSListenerRK9CHBStringS4_=0x087d74c0 _ZN17CFolderSourceInfoC1Ev=0x087b9bcc _ZN17CFolderTrackQueryC1EP21CPMMEPlayerFolderCtrlP18CFolderSyncFiltersRK9CHBStringS6_=0x087da1cc _ZN18CFolderFilterQueryC1EP17CMediaDMSListenerRK9CHBStringS4_=0x087d6b14 _ZN18CFolderMmeListenerC2Ev=0x084666e0 _ZN18CFolderSyncFiltersC1Ev=0x087dbd94 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN19CFolderContentQueryC1EP17CMediaDMSListenerRK9CHBStringS4_=0x087daa44 _ZN19CFolderPendingStateC1Ev=0x087b9bf0 _ZN24CFolderMediaSyncListenerC2Ev=0x0918de14 _ZTV17CMediaDMSListener=0x09930108 _ZTV21CPMMEPlayerFolderCtrl=0x0960e6a0 */
#pragma interface
#include "CMediaQuery.h"

class CFolderResponses;
class CPMMEPlayerFolderCtrl;

class CFolderSubCtrl {
public:
    CFolderSubCtrl();
    virtual ~CFolderSubCtrl();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
};

class CMediaDMSListener {
public:
    virtual ~CMediaDMSListener();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};

class CFolderMmeListener {
public:
    CFolderMmeListener();
    virtual ~CFolderMmeListener();
    virtual void onMmeEvent(int event);

private:
    int m_4[3];
};

class CFolderMediaSyncListener {
public:
    CFolderMediaSyncListener();
    virtual ~CFolderMediaSyncListener();
    virtual void onSyncEvent(int event);

private:
    int m_4[3];
};

class CFolderTempTables {
public:
    const CHBString &trackTempTable() const __asm__("FUN_087b77a8");
    const CHBString &folderTempTable() const __asm__("FUN_087b77c8");

    int m_kind;
};

class CFolderSyncFilters {
public:
    CFolderSyncFilters();

private:
    int m_0[5];
};

class CFolderPathQuery {
public:
    CFolderPathQuery(CMediaDMSListener *listener, const CHBString &trackTable, const CHBString &folderTable);

private:
    int m_0[20];
};

class CFolderContentQuery {
public:
    CFolderContentQuery(CMediaDMSListener *listener, const CHBString &trackTable, const CHBString &folderTable);

private:
    int m_0[21];
};

class CFolderTrackQuery {
public:
    CFolderTrackQuery(CPMMEPlayerFolderCtrl *owner, CFolderSyncFilters *filters, const CHBString &trackTable,
                      const CHBString &folderTable);

private:
    int m_0[51];
};

class CFolderCountQuery {
public:
    CFolderCountQuery(CPMMEPlayerFolderCtrl *owner, const CHBString &trackTable, const CHBString &folderTable);

private:
    int m_0[48];
};

class CFolderScopeQuery {
public:
    CFolderScopeQuery(CMediaDMSListener *listener, const CHBString &trackTable, const CHBString &folderTable);

private:
    int m_0[20];
};

class CFolderFilterQuery {
public:
    CFolderFilterQuery(CMediaDMSListener *listener, const CHBString &trackTable, const CHBString &folderTable);

private:
    int m_0[20];
};

class CFolderTrackPath {
public:
    CFolderTrackPath();

    CPlaylistEntryList m_path;
    CHBString m_file;
    long long m_entryID;
};

class CFolderMediumKey {
public:
    CFolderMediumKey();

    long long m_deviceID;
    int m_mediaID;
};

typedef void (CPMMEPlayerFolderCtrl::*FolderQueueHandler)();

class CFolderQueryQueue {
public:
    CFolderQueryQueue();
    void setHandler(CPMMEPlayerFolderCtrl *owner, FolderQueueHandler handler) __asm__("FUN_087b78d4");

private:
    int m_0[5];
};

class CFolderModeCtrl {
public:
    CFolderModeCtrl(CPMMEPlayerFolderCtrl *owner, int mode);

private:
    int m_0[14];
};

class CFolderSelection {
public:
    CFolderSelection(int capacity);

private:
    int m_0[14];
};

class CFolderEntryCache {
public:
    CFolderEntryCache();

private:
    int m_0[10];
};

class CFolderSourceInfo {
public:
    CFolderSourceInfo();

private:
    int m_0[26];
};

class CFolderPendingState {
public:
    CFolderPendingState();

private:
    int m_0[22];
};

class CFolderDetailInfo {
public:
    CFolderDetailInfo();

private:
    int m_0[24];
};

class CFolderMediaStore {
public:
    static CFolderMediaStore *get(const char *name) __asm__("FUN_08465ab4");
};

class CFolderMediaSync {
public:
    static CFolderMediaSync *get(const char *name) __asm__("FUN_0918d630");
    void addListener(unsigned id, CFolderMediaSyncListener *listener) __asm__("FUN_0918d6a4");
};

extern const char sMediaStore[] __asm__("s_09611b1c");
extern const char sMediaSync[] __asm__("s_09611b28");
extern const char sNoFile[] __asm__("s_0960fe54");
extern const FolderQueueHandler queueHandler __asm__("d_09611b34");

class CPMMEPlayerFolderCtrl : public CFolderSubCtrl,
                              public CMediaDMSListener,
                              public CFolderMmeListener,
                              public CFolderMediaSyncListener {
public:
    CPMMEPlayerFolderCtrl(CFolderResponses *responses, const CFolderTempTables &tempTables, int cacheValid,
                          int tracksessionCount, const char *tracksessions);
    virtual ~CPMMEPlayerFolderCtrl();

private:
    CPMMEPlayerFolderCtrl *self() __asm__("FUN_087b7798") __attribute__((const));

    CMediaResultSet *m_syncFlagForMsidQuery;
    CMediaResultSet *m_syncFlagForFolderQuery;
    CFolderPathQuery m_pathQuery;
    CFolderContentQuery m_contentQuery;
    CFolderTrackQuery m_trackQuery;
    CFolderCountQuery m_countQuery;
    CFolderScopeQuery m_scopeQuery;
    CFolderFilterQuery m_filterQuery;
    CFolderPathQuery *m_timestampObserver;
    CFolderPathQuery *m_defaultObserver;
    int m_308[2];
    long long m_folderCount;
    long long m_playlistCount;
    int m_cacheValid;
    CFolderTrackPath m_trackPath;
    int m_ftype;
    int m_trackCount;
    int m_unknownCount;
    int m_folderOffset;
    int m_folderCount2;
    CPlaylistEntry m_entry;
    int m_syncPending;
    int m_lastSyncPending;
    unsigned long long m_syncOptions;
    long long m_detailEntryID;
    int m_3a0;
    int m_skipPrevious;
    int m_playlistMode;
    unsigned long long m_playlistID;
    CHBString m_playlistName;
    long long m_mediumID;
    CFolderSyncFilters m_syncFilters;
    unsigned long long m_maxTimestamp;
    unsigned long long m_ownTimestamp;
    unsigned long long m_globalTimestamp;
    unsigned m_sizeFlags;
    unsigned m_3f0;
    unsigned long long m_requestID;
    int m_requestType;
    int m_requestIndex;
    int m_requestCount;
    CMediaDMSFacade *m_dmsFacade;
    CFolderResponses *m_responses;
    CFolderMediumKey m_medium;
    CFolderPath m_path;
    long long m_skipFolderID;
    int m_createTrackTemp;
    unsigned long long m_trackTempStamp;
    unsigned long long m_458;
    int m_timestampUpdate;
    CFolderMediaStore *m_mediaStore;
    CFolderMediaSync *m_mediaSync;
    CFolderTempTables m_tempTables;
    CMediaResultSet *m_nextFolderQuery;
    CMediaResultSet *m_folderQuery;
    CMediaResultSet *m_countTracksQuery;
    CMediaResultSet *m_countFoldersQuery;
    CMediaResultSet *m_rootFolderQuery;
    CMediaResultSet *m_foldersInFolderQuery;
    CMediaResultSet *m_detailInfoQuery;
    CMediaResultSet *m_trackPositionQuery;
    CMediaResultSet *m_folderPositionQuery;
    CMediaResultSet *m_firstQuery;
    CMediaResultSet *m_secondQuery;
    CMediaResultSet *m_fullPathLibQuery;
    CMediaResultSet *m_firstTrackInFolderQuery;
    CMediaResultSet *m_skipQuery;
    CMediaResultSet *m_fidQuery;
    CFolderQueryQueue m_queue;
    CFolderModeCtrl m_modeCtrl;
    CMediaResultSet *m_waitQuery;
    CMediaResultSet *m_modeFidQuery;
    CMediaResultSet *m_firstAudioQuery;
    CMediaResultSet *m_firstVideoQuery;
    CMediaResultSet *m_offsetQuery;
    int m_50c;
    CFolderSelection m_selection;
    CFolderEntryCache m_entryCache;
    int m_entryCacheState;
    CFolderSourceInfo m_source;
    unsigned long long m_currentID;
    int m_tracksessionCount;
    const char *m_tracksessions;
    CFolderPendingState m_pendingState;
    CFolderDetailInfo m_detailInfo;
};

CPMMEPlayerFolderCtrl::CPMMEPlayerFolderCtrl(CFolderResponses *const responses, const CFolderTempTables &tempTables,
                                             int cacheValid, const int tracksessionCount,
                                             const char *tracksessions)
    : m_syncFlagForMsidQuery(0), m_syncFlagForFolderQuery(0),
      m_pathQuery(self(), tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_contentQuery(self(), tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_trackQuery(self(), &m_syncFilters, tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_countQuery(self(), tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_scopeQuery(self(), tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_filterQuery(self(), tempTables.trackTempTable(), tempTables.folderTempTable()),
      m_timestampObserver(&m_pathQuery), m_defaultObserver(&m_pathQuery), m_cacheValid(cacheValid), m_ftype(0),
      m_trackCount(0), m_unknownCount(0), m_folderOffset(0), m_folderCount2(-1), m_syncPending(0),
      m_lastSyncPending(0), m_syncOptions(0), m_detailEntryID(0), m_3a0(0), m_skipPrevious(0), m_playlistMode(0),
      m_playlistID(0), m_mediumID(0), m_maxTimestamp(0), m_ownTimestamp(0), m_globalTimestamp(0), m_sizeFlags(0),
      m_3f0(0), m_dmsFacade(0), m_responses(responses), m_skipFolderID(0), m_timestampUpdate(0),
      m_mediaStore(CFolderMediaStore::get(sMediaStore)), m_mediaSync(CFolderMediaSync::get(sMediaSync)),
      m_tempTables(tempTables), m_nextFolderQuery(0), m_folderQuery(0), m_countTracksQuery(0),
      m_countFoldersQuery(0), m_rootFolderQuery(0), m_foldersInFolderQuery(0), m_detailInfoQuery(0),
      m_trackPositionQuery(0), m_folderPositionQuery(0), m_firstQuery(0), m_secondQuery(0), m_fullPathLibQuery(0),
      m_firstTrackInFolderQuery(0), m_skipQuery(0), m_fidQuery(0), m_modeCtrl(self(), 0), m_waitQuery(0),
      m_modeFidQuery(0), m_firstAudioQuery(0), m_firstVideoQuery(0), m_selection(0), m_entryCacheState(-1),
      m_currentID(0), m_tracksessionCount(tracksessionCount), m_tracksessions(tracksessions)
{
    m_medium.m_mediaID = 0;
    m_medium.m_deviceID = 0;
    m_trackPath.m_file = sNoFile;
    m_trackPath.m_entryID = 0;
    m_requestID = 0;
    m_requestType = 0;
    m_requestIndex = 0;
    m_requestCount = 0;
    m_createTrackTemp = 0;
    m_trackTempStamp = 0;
    m_458 = 0;
    m_queue.setHandler(this, queueHandler);
    m_mediaSync->addListener(0xc0000001, this);
}
