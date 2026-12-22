#ifndef CPMMEPLAYERFOLDERCTRL_H
#define CPMMEPLAYERFOLDERCTRL_H

#pragma interface

#include "CMediaQuery.h"
#include "CMmePlaybackUpdate.h"

struct SPlaybackModeState {
    int m_0[4];
};

struct SFolderTracksession {
    int m_0;
    int scope;
    int mode;
    int m_12;
    const char *folderSql;
    const char *contentSql;
    const char *playlistSql;
};

struct CFolderTracksessionList {
    int count;
    SFolderTracksession *data;
};

class CPlaybackModeList {
public:
    CPlaybackModeList();
    ~CPlaybackModeList();
    void resize(int count, const SPlaybackModeState &fill) __asm__("FUN_0878b524");
    void append(const SFolderTracksession &session) __asm__("FUN_0878b6c4");

private:
    int m_0[7];
};

struct CFolderEntryRange {
    int m_0[2];
};

struct CFolderEntryNames {
    int m_0;
};

class CFolderDetailInfo;

class CFolderResponses {
public:
    virtual void responseSlot0();
    virtual void responseSlot1();
    virtual void responseSlot2();
    virtual void responseSlot3();
    virtual void responseSlot4();
    virtual void responseSlot5();
    virtual void updateFolderPath(const CFolderPath &path);
    virtual void updateListSize(unsigned size);
    virtual void updateSourceType(int type);
    virtual void updatePlaybackModes(const CPlaybackModeList &modes);
    virtual void updateSourceFlags(const int &flags);
    virtual void updateSyncProgress(unsigned count);
    virtual void responseSlot12();
    virtual void updateFirstTrack(const unsigned long long &trackID, const int &error);
    virtual void updateEntries(const CPlaylistEntryList &entries, const int &start);
    virtual void updateDetailInfo(const CFolderDetailInfo &info);
    virtual void responseSlot16();
    virtual void updateRating(const unsigned long long &entryID, const int &rating);
    virtual void requestMetadata(unsigned event);
    virtual void responseSlot19();
    virtual void updateNextFolder(const long long &entryID, const unsigned long long &playlistID,
                                  const CHBString &playlistName, const CFolderPath &path, const long long &parentID);
    virtual void updateFolder(const long long &entryID, const unsigned long long &playlistID,
                              const CHBString &playlistName, const CFolderPath &path, const long long &parentID);
    virtual void updatePlaylistPath(const CPlaylistEntryList &path, const CHBString &file, const long long &entryID,
                                    const long long &parentID, int flags);
    virtual void updateSelection(const unsigned long long &entryID, const CFolderEntryRange &range, const CFolderEntryNames &names,
                                 const CPlaylistEntryList &entries, const long long &position);
    virtual void requestTracksession(const long long &mediumID, int restart);
    virtual void responseSlot25();
    virtual void responseSlot26();
    virtual void timestampUpdated();
    virtual void responseSlot28();
    virtual void responseSlot29();
    virtual const CFolderPath &currentPath();
    virtual void responseSlot31();
    virtual void responseSlot32();
    virtual const int &contentFilter();
    virtual const int &currentFlags();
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

class CFolderSubCtrl {
public:
    virtual ~CFolderSubCtrl();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void setPath(const CFolderPath &path);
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
    virtual void selectEntries(const unsigned long long &entryID, const int &type, const int &index,
                               const int &count);
    virtual void syncFile(const CHBString &file);
    virtual void syncPlaylistFile(const CHBString &file);
    virtual void vf28();
    virtual void vf29();
    virtual void selectRoot(const long long &mediaID);
    virtual void selectContent();
    virtual void vf32();
    virtual void requestFolders(const int &offset, const int &count);
    virtual void vf34();
    virtual void foldersComplete(CMediaResultSet *result, int state);
    virtual void selectionChanged();
};

class CFolderMmeListener {
public:
    virtual ~CFolderMmeListener();
    virtual void onMmeEvent(int event);

private:
    int m_4[3];
};

class CFolderMediaSyncListener {
public:
    virtual ~CFolderMediaSyncListener();
    virtual void onSyncEvent(int event);

private:
    int m_4[3];
};

struct SFolderSyncedMedium {
    long long m_id;
    int m_value;
    unsigned long long m_stamp;
};

struct CFolderSyncedMedia {
    SFolderSyncedMedium &operator[](int i) __asm__("FUN_0876f000");

    int m_count;
    int m_capacity;
    SFolderSyncedMedium *m_data;
    SFolderSyncedMedium m_default;
};

class CFolderTempTables;

class CFolderMediaSync {
public:
    void removeListener(CFolderMediaSyncListener *listener) __asm__("FUN_0918d6cc");
    void setActiveMedia(unsigned long long deviceID, int enabled, unsigned long long mediaID, int a,
                        const CFolderTempTables &tables) __asm__("FUN_0918d768");

    char m_0[0xd8];
    CFolderSyncedMedia m_media;
    char m_f8[0x108 - 0xd8 - sizeof(CFolderSyncedMedia)];
    int m_state;
};

struct SFolderSyncProgress {
    int m_0[2];
    long long m_timestamp;
    unsigned m_updated;
    int m_14;
    int m_pass;
};

struct SFolderStoreStatus {
    char m_0[16];
    int m_eventState;
    char m_14[16];
    int m_updateState;
    int m_state;
    int m_event;
    long long m_storeID;
    int m_busy;
};

struct CFolderMediaStore {
    void syncFolder(const long long &folderID) __asm__("FUN_08465bd4");
    const SFolderStoreStatus &status() const { return m_status; }
    const int &eventState() const { return m_status.m_eventState; }
    const int &event() const { return m_status.m_event; }
    const long long &storeID() const { return m_status.m_storeID; }
    const int &state() const { return m_status.m_state; }
    const int &busy() const { return m_status.m_busy; }
    const SFolderSyncProgress &progress() const { return m_progress; }

    char m_0[0xbc];
    SFolderStoreStatus m_status;
    char m_f8[0x100 - 0xf8];
    SFolderSyncProgress m_progress;
};

class CFolderMediaTables {
public:
    CFolderMediaTables(int capacity);
    ~CFolderMediaTables();
    void append(const CHBString &table) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

class CFolderMediumKey;

class CFolderTimestampObserver {
public:
    virtual void observerSlot0();
    virtual void observerSlot1();
    virtual void setMedia(int present);
    virtual void setSource(const CFolderMediumKey &key);
    virtual int setFolderPath(const CFolderPath &path);
    virtual void setTypeFlags(const int &flags);
    virtual void updateMaxTimestamp(const unsigned long long &timestamp);
    virtual CPlaylistEntryList *cachedEntries(const int &kind, const int &index, const int &count);
    virtual int setMediaId(const int &mediaId);
    virtual void observerSlot9();
    virtual CMediaResultSet *selectCountFolders();
    virtual void observerSlot11();
    virtual int executeCreateTrackTemp();
};

class CFolderPathQuery {
public:
    ~CFolderPathQuery();

private:
    int m_0[20];
};

class CFolderContentQuery : public CFolderTimestampObserver {
public:
    ~CFolderContentQuery();

private:
    int m_4[20];
};

class CFolderTrackQuery : public CFolderTimestampObserver {
public:
    ~CFolderTrackQuery();

private:
    int m_4[50];
};

class CFolderCountQuery {
public:
    ~CFolderCountQuery();
    CPlaylistEntryList *cachedEntries(const int &kind, const int &index, const int &count) __asm__("FUN_087d792a");
    void setMedia(int present) __asm__("FUN_087d8904");
    void setSource(const CFolderMediumKey &key) __asm__("FUN_087d7904");
    void setTypeFlags(const int &flags) __asm__("FUN_087d791c");
    void setFolderPath(const CFolderPath &path) __asm__("FUN_087d7b48");
    int setMediaId(const int &mediaId) __asm__("FUN_087d864c");

private:
    int m_0[48];
};

class CFolderScopeQuery : public CFolderTimestampObserver {
public:
    ~CFolderScopeQuery();

private:
    int m_4[19];
};

class CFolderFilterQuery : public CFolderTimestampObserver {
public:
    ~CFolderFilterQuery();

    int m_4[19];
    CFolderTimestampObserver *m_timestampObserver;
    CFolderTimestampObserver *m_defaultObserver;
    int m_58[2];
    long long m_folderCount;
    long long m_playlistCount;
    int m_cacheValid;
};

class CFolderTempTables {
public:
    const CHBString &trackTempTable() const __asm__("FUN_087b77a8");
    const CHBString &folderTempTable() const __asm__("FUN_087b77c8");

    int m_kind;
};

class CFolderContentFilters {
public:
    int find(const unsigned long long &filter) const __asm__("FUN_087b96b4");
};

class CFolderSyncState {
public:
    ~CFolderSyncState();
    const CFolderContentFilters &contentFilters() const __asm__("FUN_087dbd38");

    int m_0[5];
    unsigned long long m_maxTimestamp;
    unsigned long long m_ownTimestamp;
    unsigned long long m_globalTimestamp;
    unsigned m_sizeFlags;
    unsigned m_30;
    unsigned long long m_requestID;
    int m_requestType;
    int m_requestIndex;
    int m_requestCount;
};

class CFolderMediumKey {
public:
    CFolderMediumKey();
    ~CFolderMediumKey();
    CFolderMediumKey &operator=(const CFolderMediumKey &key) __asm__("FUN_091825cc");
    union {
        int m_0[3];
        struct {
            long long m_deviceID;
            int m_mediaID;
        };
    };
};

class CFolderQueryQueue {
public:
    ~CFolderQueryQueue();
    void reset() __asm__("FUN_087a4f20");
    int state() __asm__("FUN_087a4f10");

private:
    int m_0[5];
};

class CPMMEPlayerFolderCtrl;

typedef void (CPMMEPlayerFolderCtrl::*FolderQueryHandler)(int id, CMediaResultSet *result);

class CFolderModeCtrl {
public:
    ~CFolderModeCtrl();
    void cancel(CMediaResultSet *result) __asm__("FUN_087bf3f4");
    CMediaResultSet *select(FolderQueryHandler handler, int id, int count, const CHBString &sql, int start, int a,
                            int b, int c, const CHBVariant64 *arguments, int e) __asm__("FUN_087bf720");

    int m_0[14];
    CMediaResultSet *m_waitQuery;
    CMediaResultSet *m_fidQuery;
    CMediaResultSet *m_firstAudioQuery;
    CMediaResultSet *m_firstVideoQuery;
    CMediaResultSet *m_offsetQuery;
    int m_4c;
};

struct SFolderSelectionEntry {
    SFolderSelectionEntry();

    long long folderID;
    long long parentID;
    CHBString name;
    long long position;
};

class CFolderSelection {
public:
    ~CFolderSelection();
    void reset() __asm__("FUN_087bda78");
    void set(const long long &fid, const SFolderSelectionEntry &entry) __asm__("FUN_087bd69c");

private:
    int m_0[14];
};

class CFolderEntryCache {
public:
    ~CFolderEntryCache();

    union {
        CFolderEntryRange m_range;
        long long m_parentID;
    };
    CFolderEntryNames m_names;
    CPlaylistEntry m_entry;
    int m_state;
};

struct CFolderSourceInfo {
    long long deviceID;
    long long mediaID;
    long long m_10;
    long long position;
    long long m_20;
    int flags;
    int m_2c;
    int type;
    int m_34;
    CHBString file;
    CHBString m_3c;
    CFolderPath path;
};

class CFolderRowCache {
public:
    ~CFolderRowCache();

    CFolderSourceInfo m_source;
    unsigned long long m_currentID;
    CFolderTracksessionList m_tracksessions;
};

class CFolderPendingState {
public:
    ~CFolderPendingState();

    CFolderPath m_path;
    int m_flags;
    CPlaylistEntryList m_entries;
    int m_84;
};

class CFolderDetailInfo {
public:
    ~CFolderDetailInfo();

    unsigned long long entryId;
    CHBString name;
    int type;
    CHBString displayName;
    unsigned long long m_20;
    unsigned long long m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    unsigned long long m_64;
    unsigned long long m_72;
    unsigned long long m_80;
    int m_88;
};

class CFolderTrackCounters {
public:
    ~CFolderTrackCounters();

    CPlaylistEntryList m_path;
    CHBString m_file;
    long long m_entryID;
    int m_ftype;
    int m_trackCount;
    int m_unknownCount;
    int m_folderOffset;
    unsigned m_folderCount;
};

class CPMMEPlayerFolderCtrl : public CFolderSubCtrl,
                              public CMediaDMSListener,
                              public CFolderMmeListener,
                              public CFolderMediaSyncListener {
public:
    CPMMEPlayerFolderCtrl(CFolderResponses *responses, const CFolderTempTables &tempTables, int a, int b,
                          const char *name);
    virtual ~CPMMEPlayerFolderCtrl();
    virtual void selectRoot(const long long &mediaID);
    virtual void selectContent();
    void setActive(const int &active) __asm__("FUN_087c0a64");
    void updatePlaybackModes() __asm__("FUN_087bd01c");
    void setFolderTrackSize() __asm__("FUN_087ba254");
    void requestFolderForTrack(const long long &trackID) __asm__("FUN_087b9c50");
    void requestNextFolderForTrack(const long long &trackID) __asm__("FUN_087baeac");
    void setRating(const unsigned long long &entryID, const int &rating) __asm__("FUN_087bdb48");
    int getCachedFolder(const unsigned long long &entryID, CFolderPath &path, CHBString &folder, CHBString &file,
                        int &flags) __asm__("FUN_087bb5e8");
    void waitForFid(const long long &fid) __asm__("FUN_087c0064");
    void requestFidByPath(const CHBString &folder, const CHBString &file) __asm__("FUN_087bfaf4");
    int updateMaxTimestamp(const unsigned long long &timestamp) __asm__("FUN_087bdcb0");
    void publishGlobalTimestamp() __asm__("FUN_087be918");
    void requestFirstTracks() __asm__("FUN_087bfc48");
    void requestTrackPosition(const long long &trackID) __asm__("FUN_087bed10");
    void requestFolderPosition(const long long &folderID) __asm__("FUN_087bee7c");
    void requestPlaylistFidByPath(const CHBString &path) __asm__("FUN_087bf85c");
    void onExecuted(int id, const int &error) __asm__("FUN_087bc030");
    void onEntries(CPlaylistEntryList &entries, const int &start, int valid) __asm__("FUN_087bc1ec");
    void setPath(const CFolderPath &path) __asm__("FUN_087bb1f4");
    void selectSyncFlagForFolder() __asm__("FUN_087ba8dc");
    void onFolderRows(CMediaResultSet *folders, CMediaResultSet *tracks) __asm__("FUN_087bc3ac");
    void valuesChanged(const int &error, CMediaResultSet *result) __asm__("FUN_087be3dc");
    void vcDetailInfo(CMediaResultSet *result) __asm__("FUN_087b7d04");
    void vcCountTracks(CMediaResultSet *result) __asm__("FUN_087be04c");
    void vcCountFolders(CMediaResultSet *result) __asm__("FUN_087b81b8");
    void vcRootFolder(CMediaResultSet *result) __asm__("FUN_087bbb6c");
    void vcFoldersInFolder(CMediaResultSet *result) __asm__("FUN_087b8ac4");
    void vcGetPosFromTrackTemp(CMediaResultSet *result) __asm__("FUN_087b8244");
    void vcFoldersFromFolderTemp(CMediaResultSet *result) __asm__("FUN_087b8398");
    void vcGetFolderFromTrack(CMediaResultSet *result) __asm__("FUN_087bb734");
    void vcGetInfoFromFolder(CMediaResultSet *result) __asm__("FUN_087bc7f8");
    void vcFolderForRepeat(CMediaResultSet *result) __asm__("FUN_087ba020");
    void vcFolderForSetTrack(CMediaResultSet *result) __asm__("FUN_087b9dc8");
    void vcFullPathLib(CMediaResultSet *result) __asm__("FUN_087b84e8");
    void vcGetFirstTrackInFolder(CMediaResultSet *result) __asm__("FUN_087b868c");
    void vcFolderList(CMediaResultSet *result) __asm__("FUN_087b8e5c");
    void vcGetFid(CMediaResultSet *result) __asm__("FUN_087b87cc");
    void vcGetSyncFlagForMsid(CMediaResultSet *result) __asm__("FUN_087ba5dc");
    void vcGetSyncFlagForFolder(CMediaResultSet *result) __asm__("FUN_087baaa8");
    void onTimestamp(int id, CMediaResultSet *result) __asm__("FUN_087b8958");
    void dropTemp() __asm__("FUN_087b96f8");
    void selectResult(const int &error, CMediaResultSet *result) __asm__("FUN_087b8bd0");
    void setSource(const CFolderMediumKey &key) __asm__("FUN_087c0588");
    void setSource(const CFolderSourceInfo &source, int cacheValid) __asm__("FUN_087c0670");
    void refreshPlaybackModes() __asm__("FUN_087bd120");
    void addMode() __asm__("FUN_087c01a0");
    void select() __asm__("FUN_087b93a4");
    void selectRootFolder(const long long &mediaID) __asm__("FUN_087b9464");
    void requestPosition(const unsigned long long &entryID, const long long &position) __asm__("FUN_087b9834");
    void stopQueries() __asm__("FUN_087c046c");
    unsigned long long lastSyncTimestamp() __asm__("FUN_087ba460");
    void buildSelect(const int &mode, const unsigned long long &entryID, const unsigned long long &folderID,
                     const CHBString &device, int unused, const unsigned long long &contentType, CHBString &sql)
        __asm__("FUN_087b7a44");
    void requestEntries(const unsigned long long &entryID, const int &type, const int &index, const int &count)
        __asm__("FUN_087bde28");
    void selectEntriesNow(const unsigned long long &entryID, const int &type, const int &index, const int &count)
        __asm__("FUN_087befe8");
    void onFidResult(int id, CMediaResultSet *result) __asm__("FUN_087bd700");
    void vcGetOffsetFromPlaylistTrack(int id, CMediaResultSet *result) __asm__("FUN_087bbd64");
    void selectInfoFromFolder(const long long &folderID) __asm__("FUN_087b91a8");
    void selectMode(const long long &folderID) __asm__("FUN_087b8d54");
    void onMediaStoreUpdate(const CMmePlaybackUpdate &update) __asm__("FUN_087be940");
    void tablesChanged(const CFolderMediaTables &tables) __asm__("FUN_087ba9bc");
    void requestPlaylistOffset(const long long &playlistID, const long long &trackID) __asm__("FUN_087bfe64");
    unsigned long long parentTypeFlags() __asm__("FUN_087baca8");
    void skipFolder(const CFolderPath &path, const unsigned long long &trackID, int previous) __asm__("FUN_087bad34");

protected:
    const char *playlistName() const __asm__("FUN_087b7964");
    void traceEntry(const CPlaylistEntry &entry) __asm__("FUN_087b7c44");
    void traceTrack(const CPlaylistEntry &entry) __asm__("FUN_087b9880");
    CHBString rowString(const CMediaRow &row, int column) __asm__("FUN_087a4ce4");
    int rowInt(const CMediaRow &row, int column) __asm__("FUN_087a4d24");
    long long rowInt64(const CMediaRow &row, int column) __asm__("FUN_087a4d60");
    unsigned long long rowUInt64(const CMediaRow &row, int column) __asm__("FUN_087a4da4");
    CPlaylistEntry entryFromEnd(const CFolderPath &path, const int &index) const __asm__("FUN_087bac60");
    CPlaylistEntry lastEntry(const CFolderPath &path) const __asm__("FUN_087ba894");
    void setPlaylist(const CPlaylistEntry &entry) __asm__("FUN_087b78e8");
    void clearPlaylist() __asm__("FUN_087b7914");
    CPlaylistEntry rootEntry() const __asm__("FUN_087b79d4");
    CHBString folderName(const CFolderPath &path) const __asm__("FUN_087bb0c0");
    void stopQuery(CMediaResultSet **query) __asm__("FUN_0879cea0");

    CMediaResultSet *m_syncFlagForMsidQuery;
    CMediaResultSet *m_syncFlagForFolderQuery;
    CFolderPathQuery m_pathQuery;
    CFolderContentQuery m_contentQuery;
    CFolderTrackQuery m_trackQuery;
    CFolderCountQuery m_countQuery;
    CFolderScopeQuery m_scopeQuery;
    CFolderFilterQuery m_filterQuery;
    CFolderTrackCounters m_counters;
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
    CFolderSyncState m_syncState;
    CMediaDMSFacade *m_dmsFacade;
    CFolderResponses *m_responses;
    CFolderMediumKey m_medium;
    CFolderPath m_path;
    long long m_skipFolderID;
    int m_createTrackTemp;
    unsigned long long m_trackTempStamp;
    int m_458[2];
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
    CFolderSelection m_selection;
    CFolderEntryCache m_entryCache;
    CFolderRowCache m_rowCache;
    CFolderPendingState m_pendingState;
    CFolderDetailInfo m_detailInfo;
};

#endif
