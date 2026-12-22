#ifndef CPMMEDIRECTEDSYNCCTRL_H
#define CPMMEDIRECTEDSYNCCTRL_H

#pragma interface

#include "CMMEDSyncAutoplay.h"
#include "CMediumInfo.h"
#include "CPDSyncTransactions.h"

#define DEVICE_TYPE_CDC 2
#define PROPERTY_VALID 2
#define MAX_SLOTS 6
#define DRIVE_NOTIFICATION_LOADER_STATE 0xc0000000
#define DRIVE_NOTIFICATION_SLOT_INFORMATION 0xc0000004
#define LOADER_STATE_TRAY_CHANGE 5
#define PLAY_MODE_CACHE_SIZE 1

enum ESlotStatus {
    SLOTSTATUS_UNKNOWN,
    SLOTSTATUS_DISCIN,
    SLOTSTATUS_EMPTY
};

enum EControlStatus {
    CONTROL_STATUS_IDLE,
    CONTROL_STATUS_RESTORING = 2,
    CONTROL_STATUS_SWITCHING_SLOT = 3,
    CONTROL_STATUS_SETTING_MEDIUM = 4,
    CONTROL_STATUS_AUTOPLAY = 5
};

enum EAutoplayResult {
    AUTOPLAY_SUCCEEDED = 1,
    AUTOPLAY_NO_TRACKS = 2
};

enum EMediumLookup {
    MEDIUM_UNKNOWN,
    MEDIUM_ON_ACTIVE_DEVICE,
    MEDIUM_ON_OTHER_DEVICE
};

class CMediumLookup {
public:
    CMediumLookup(EMediumLookup lookup) : m_lookup(lookup) {}
    operator EMediumLookup() const { return m_lookup; }

private:
    EMediumLookup m_lookup;
};

class CDSyncBrowseState {
public:
    CDSyncBrowseState();
    ~CDSyncBrowseState();

private:
    int m_0[7];
};

class CDSyncMediumList {
public:
    CMediumInfo &operator[](int i) __asm__("FUN_0876eeec");
    int size() const { return m_count; }

private:
    int m_count;
};

struct CDSyncMediaService {
    int m_0[25];
    CDSyncMediumList media;
};

struct CDSyncTrackInfo {
    unsigned long long id;
    CHBString title;
    int m_12;
    CHBString artist;
};

class CDSyncResponses {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void responseSource(const CDSyncSourceKey &key);
    virtual void responseFolderPath(const CFolderPath &path);
    virtual void responseEntriesCount(int count);
    virtual void responseContentFilter(int filter);
    virtual void responseBrowseState(const CDSyncBrowseState &state);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void responseTrackInfo(const CDSyncTrackInfo &info);
    virtual void responseFullName(const unsigned long long &entryID, const CHBString &fullName);
    virtual void responseRating(const long long &entryID, const int &rating);
    virtual void responseError(int error);
    virtual void vf19();
    virtual void responseFolderForSetTrack(const long long &entryID, const long long &folderID, const CHBString &title,
                                           const CFolderPath &path, const long long &offset);
    virtual void responseFolderForPlayMode(const long long &entryID, const long long &folderID, const CHBString &title,
                                           const CFolderPath &path, const long long &offset);
    virtual void responsePlaybackFolderPath(const CFolderPath &path, const CHBString &title, const long long &offset,
                                            const long long &entryID, int error);
    virtual void responseAutoplay(const long long &entryID, const long long &folderID, const CHBString &title,
                                  const CFolderPath &path, const long long &offset);
    virtual void removeLastMode(const unsigned long long &mediumID, int a);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual const CMediumInfo &getMedium(const long long &mediumID);
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual const int &getEntriesCount();

    CDSyncMediumList &getMedia() const { return m_mediaService->media; }

private:
    int m_4[14];
    CDSyncMediaService *m_mediaService;
};

struct SPickupInfo {
    int m_0;
    int loaderState;
    int slot;
    int m_12[5];
};

class CDSyncSlotStatusList {
public:
    int &operator[](int slot) __asm__("FUN_083c9e78");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[6];
};

class CDSyncDriveControl {
public:
    static CDSyncDriveControl *get(const char *name) __asm__("FUN_0844cbe8");
    void disconnect() __asm__("FUN_0844cc2c");
    void moveToSlot(int slot) __asm__("FUN_0844cd88");
    const SPickupInfo &getPickupInfo() const { return m_pickupInfo; }
    CDSyncSlotStatusList &getSlotStatus() { return m_slotStatus; }
    int getPickupInfoStatus() const { return m_pickupInfoStatus; }

private:
    int m_0[39];
    CDSyncSlotStatusList m_slotStatus;
    SPickupInfo m_pickupInfo;
    int m_pickupInfoStatus;
};

enum EMediaStoreEvent {
    MEDIASTORE_EVENT_INSERTED,
    MEDIASTORE_EVENT_REMOVED,
    MEDIASTORE_EVENT_UNCHANGED,
    MEDIASTORE_EVENT_SYNCSTARTED,
    MEDIASTORE_EVENT_SYNCFIRSTFID,
    MEDIASTORE_EVENT_1PASSCOMPLETE,
    MEDIASTORE_EVENT_2PASSCOMPLETE,
    MEDIASTORE_EVENT_3PASSCOMPLETE,
    MEDIASTORE_EVENT_SYNCCOMPLETE,
    MEDIASTORE_EVENT_SYNCABORTED,
    MEDIASTORE_EVENT_SYNCSKIPPED
};

#define MME_NOTIFICATION_MEDIASTORE_EVENT 0x80000001

struct SMediaStoreEvent {
    int type;
    unsigned long long mediumID;
};

class CDSyncMmeControl {
public:
    static CDSyncMmeControl *get(const char *name) __asm__("FUN_08465ab4");
    void disconnect() __asm__("FUN_08465af8");
    const SMediaStoreEvent &getMediaStoreEvent() const { return m_mediaStoreEvent; }
    const unsigned long long &getEventMediumID() const { return m_mediaStoreEvent.mediumID; }
    int getMediaStoreEventStatus() const { return m_mediaStoreEventStatus; }

private:
    int m_0[58];
    SMediaStoreEvent m_mediaStoreEvent;
    int m_mediaStoreEventStatus;
};

class CDSyncPendingMedium {
public:
    CDSyncPendingMedium();
    ~CDSyncPendingMedium();
    int isSet() const __asm__("FUN_0879365c");
    void set(const long long &deviceID, const long long &mediumID, int a) __asm__("FUN_08793602");
    void clear() __asm__("FUN_0879364a");
    const unsigned long long &getMediumID() const __asm__("FUN_08793626");
    const long long &getDeviceID() const __asm__("FUN_08793638");

private:
    int m_0[6];
};

class CDSyncTracklistCache {
public:
    int find(const unsigned long long &entryID, CPlaylistEntry &entry, int folder) const __asm__("FUN_087954a8");
    const CFolderPath &getFolderPath() const __asm__("FUN_08793afc");

private:
    int m_0[20];
};

class CDSyncListHandling {
public:
    CDSyncListHandling(CPMMEDirectedSyncData *data);
    ~CDSyncListHandling();
    void changeFolder(const CFolderPath &path) __asm__("FUN_087cc784");
    void setEnabled(int enabled) __asm__("FUN_087cc974");
    const CDSyncTracklistCache &getCache() const { return m_cache; }

private:
    int m_0[78];
    CDSyncTracklistCache m_cache;
};

class CDSyncTracksessions {
public:
    CDSyncTracksessions(CPMMEDirectedSyncData *data);
    ~CDSyncTracksessions();
    void getBrowseState(CDSyncBrowseState &state) __asm__("FUN_087cfda8");

private:
    int m_0;
};

class CDSyncDetailTr : public CPDSyncTransaction {
public:
    CDSyncDetailTr(CPMMEDirectedSyncData *data, CDSyncTransactionHandler *handler);
    virtual ~CDSyncDetailTr();
    const CDSyncTrackInfo &getTrackInfo() const __asm__("FUN_08793a56");

private:
    int m_20[26];
};

struct SPlayModeFolder {
    SPlayModeFolder();
    ~SPlayModeFolder();

    long long entryID;
    unsigned long long folderID;
    CHBString title;
    CFolderPath path;
};

class CDSyncSlotList {
public:
    CDSyncSlotList(int capacity);
    ~CDSyncSlotList();
    const int &last() const __asm__("FUN_080d91c8");
    void append(const int &slot) __asm__("FUN_0806dfe8");
    int indexOf(const int &slot) const __asm__("FUN_08080b28");
    void remove(const int &slot) __asm__("FUN_08080bb8");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CDSyncSubCtrl {
public:
    CDSyncSubCtrl();
    virtual ~CDSyncSubCtrl();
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
};

class CDSyncMmeListener {
public:
    CDSyncMmeListener();
    virtual ~CDSyncMmeListener();
    virtual void onMmeEvent(int event);

private:
    int m_4[3];
};

class CDSyncDriveListener {
public:
    CDSyncDriveListener();
    virtual ~CDSyncDriveListener();
    virtual void onDriveEvent(int event);

private:
    int m_4[3];
};

class CDSyncSyncListener {
public:
    CDSyncSyncListener();
    virtual ~CDSyncSyncListener();
    virtual void onSyncEvent(int event);

private:
    int m_4[3];
};

CMediaDMSFacade *getDmsFacade(const CHBString &name) __asm__("FUN_08f5b488");
const char *slotStatusName(int status) __asm__("FUN_08f706d4");
const char *controlStatusName(int status) __asm__("FUN_08796f74");
void getFolderTitle(const CFolderPath &path, CHBString &title) __asm__("FUN_087972b8");

class CPMMEDirectedSyncCtrl : public CDSyncSubCtrl,
                              public CDSyncMmeListener,
                              public CAutoplayListener,
                              public CDSyncDriveListener,
                              public CDSyncTransactionObserver,
                              public CDSyncTransactionHandler,
                              public CDSyncSyncListener {
public:
    CPMMEDirectedSyncCtrl(CDSyncResponses *responses);
    virtual ~CPMMEDirectedSyncCtrl();
    virtual void onAutoplayFolder(int result, const CFolderPath &folders) __asm__("FUN_0879533c");
    void setEnabled(const int &enabled) __asm__("FUN_08794380");
    void getFolderForPlayMode(const long long &entryID) __asm__("FUN_08793d5c");
    void getFolderForSetTrack(const long long &entryID) __asm__("FUN_08795548");
    void getPlaybackFolderPath(const long long &entryID) __asm__("FUN_087956f8");
    int getCachedFolder(const long long &entryID, CFolderPath &path, CHBString &title, CHBString &file, int &flags)
        __asm__("FUN_08795910");
    CMediumLookup findDevice(const unsigned long long &mediumID, long long &deviceID) __asm__("FUN_08794190");
    int findMediumInSlot(int slot, long long &mediumID, long long &deviceID) __asm__("FUN_087959dc");
    void onMmeNotification(const SSyncNotification &notification) __asm__("FUN_08795d18");
    void onTransactionResult(CPDSyncTransaction *transaction, int result) __asm__("FUN_08794dbc");
    void onDriveNotification(const SSyncNotification &notification) __asm__("FUN_08796628");
    void onMediaListChanged() __asm__("FUN_08795aec");
    void requestSetActiveMedia(const SAutoplayPosition &position) __asm__("FUN_08796388");

private:
    void invalidateMedium()
    {
        m_data.setControlStatus(1);
        reset();
        m_responses->responseError(0xc0000002);
        m_responses->responseError(0xc0000006);
        m_responses->responseError(0xc0000005);
        m_responses->responseError(0x80000000);
    }
    void connect() __asm__("FUN_087942ac");
    void disconnect() __asm__("FUN_08794328");
    void setMedium(const long long &mediumID, const long long &deviceID) __asm__("FUN_08793b60");
    void reset() __asm__("FUN_08793b84");
    void activateMedium() __asm__("FUN_087945ec");
    int switchSlot() __asm__("FUN_08796220");

    CDSyncResponses *m_responses;
    CMediaDMSFacade *m_facade;
    CDSyncMmeControl *m_mme;
    CMediaSyncManager *m_syncManager;
    CDSyncDriveControl *m_drive;
    CPMMEDirectedSyncData m_data;
    CMMEDSyncAutoplay m_autoplay;
    CDSyncTracksessions m_tracksessions;
    CDSyncListHandling m_listHandling;
    CDSyncPendingMedium m_pendingMedium;
    CPDSyncRatingTr m_rating;
    CPDSyncFullNameTr m_fullName;
    CDSyncDetailTr m_detail;
    CPDSyncPlaybackFolderTr m_playbackFolder;
    CPDSyncPlaybackFolderTr m_setTrackFolder;
    CPDSyncPlaybackFolderTr m_playModeFolder;
    CPDSyncMetaInfoTr m_metaInfo;
    SPlayModeFolder m_cachedPlayMode;
    int m_pendingSlot;
    int m_cdcMediumCount;
    int m_slotStates[6];
    CDSyncSlotList m_slots;
};

#endif
