#ifndef CPMMEMEDIARECORDERPRESCTRL_H
#define CPMMEMEDIARECORDERPRESCTRL_H

#pragma interface

#include "CPMMEPresCtrlParts.h"

class CHBTrace;

extern "C" void *memset(void *s, int c, unsigned n);

enum { POSTPROCESSING_DELETE = 1, POSTPROCESSING_IMPORT = 2, POSTPROCESSING_SYNCMEDIA = 3 };
enum { JOB_IMPORT = 1, JOB_DELETE = 2, JOB_UPDATE = 3 };
enum { IMPORT_STATE_NONE, IMPORT_STATE_RUNNING, IMPORT_STATE_DONE, IMPORT_STATE_FAILED };

struct SActiveMedia {
    SActiveMedia();
    ~SActiveMedia();
    unsigned long long deviceID;
    unsigned mediaID;
};

struct SFolderRequest {
    unsigned long long deviceID;
    unsigned long long mediaID;
    unsigned long long entryID;
    unsigned long long playlistID;
    unsigned long long trackID;
    int isFlat;
    int m_44;
    int contentFilter;
    int m_52;
    CHBString name;
    CHBString displayName;
    CPlaylistEntryList path;
};

class CRecorderFolderCtrl {
public:
    virtual void folderCtrlSlot0();
    virtual void folderCtrlSlot1();
    virtual void setEnabled(const int &enabled);
    virtual void folderCtrlSlot3();
    virtual void folderCtrlSlot4();
    virtual void folderCtrlSlot5();
    virtual void folderCtrlSlot6();
    virtual void folderCtrlSlot7();
    virtual void requestChangeFolder(const SFolderRequest &request);
};

struct SRecorderEntryInfo {
    unsigned long long fileID;
    CHBString filename;
    CHBString title;
    int m_16;
    int duration;
    int m_24;
};

struct SRecorderProgress {
    SRecorderProgress();
    ~SRecorderProgress();
    SRecorderProgress &operator=(const SRecorderEntryInfo &info) __asm__("FUN_087740e0");

    unsigned long long fileID;
    CHBString name;
    int m_12[4];
    int state;
};

class CRecorderImport {
public:
    void setNames(const CHBString &artist, const CHBString &title) __asm__("FUN_0845c158");
    void setFormat(const unsigned long long &format) __asm__("FUN_0845bf6c");
    void setDestination(const unsigned long long &mediaID, const CHBString &folder, const int &mode) __asm__("FUN_0845bec4");
    void requestDeleteFiles(const CHBString &statement, const int &mode) __asm__("FUN_0845c23c");
    void requestClearRipCmdQueue() __asm__("FUN_0845c2e0");
    void addListener(unsigned event, CDriveControlListener *listener) __asm__("FUN_0845be10");
    void requestDeleteFolder(const unsigned long long &folderID, int count, const int &type, const int &mode) __asm__("FUN_0845c28c");

    struct SDestination {
        unsigned long long mediaID;
        int m_8[2];
        CHBString folder;
        int mode;
    };
    struct SProgress {
        int m_0[12];
        unsigned percent;
    };
    char m_0[100];
    SProgress progress;
    SDestination destination;
    char m_176[0xc8 - 0xb0];
    int progressState;
    int destinationState;
    int encodeFormatState;
    int encodingState;
    int ripModeState;
    int filenameTemplateState;
    int eventState;
    int fileState;
    char m_232[0xf8 - 0xe8];
    unsigned event;
    unsigned long long fileID;
    char m_260[0x114 - 0x104];
    int errorType;
    int errorReason;
};

struct SImportNotification {
    unsigned m_0[7];
    unsigned id;
};

struct SMediaStoreEvent {
    unsigned m_0[7];
    unsigned id;
};

struct SRecorderVolumeInfo {
    SRecorderVolumeInfo();
    ~SRecorderVolumeInfo();
    CHBString name;
    int m_4[2];
    int state;
};

struct SRecorderMessage {
    SRecorderMessage();
    ~SRecorderMessage();
    CPlaylistEntry entry;
    int reason;
};

class CRecorderServiceListener;
class CHddListener;

struct SPartitionInfo {
    int m_0[2];
    unsigned long long blockSize;
    unsigned long long usedBlocks;
    unsigned long long freeBlocks;
    int m_32[2];
};

class CPartitionList {
public:
    const SPartitionInfo &operator[](int i) const __asm__("FUN_08777d00");
    const int &size() const { return m_count; }

private:
    int m_count;
};

class CRecorderHdd {
public:
    char m_0[0x1e8];
    int partitionsState;
    char m_492[0x214 - 0x1ec];
    int mountModeState;
    char m_536[0x220 - 0x218];
    int resultState;
    int m_548;
    int result;
    CPartitionList partitions;
    char m_560[0x2f4 - 0x230];
    int mountMode;
    void addListener(unsigned event, CHddListener *listener) __asm__("FUN_0852bd30");
};

class CRecorderService {
public:
    void addListener(unsigned event, CRecorderServiceListener *listener) __asm__("FUN_0918a18c");
    int requestSync(CRecorderServiceListener *listener, const int &job) __asm__("FUN_0918a208");
};

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();
    virtual void componentSlot0();
    virtual void changeActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID);
    virtual void componentSlot2();
    virtual void componentSlot3();
    virtual void componentSlot4();
    virtual void componentSlot5();
    virtual void componentSlot6();
    virtual void componentSlot7();
    virtual void componentSlot8();
    virtual void componentSlot9();
    virtual void requestAbortImport();
    virtual void componentSlot11();
    virtual void componentSlot12();
    virtual void componentSlot13();
    virtual void componentSlot14();
    virtual void componentSlot15();
    virtual void componentSlot16();
    virtual void componentSlot17();
    virtual void componentSlot18();
    virtual void componentSlot19();
    virtual void componentSlot20();
    virtual void componentSlot21();
    virtual void componentSlot22();
    virtual void componentSlot23();
    virtual void componentSlot24();
    virtual void componentSlot25();
    virtual void componentSlot26();
    virtual void componentSlot27();
    virtual void componentSlot28();
    virtual void componentSlot29();
    virtual void componentSlot30();
    virtual void componentSlot31();
    virtual void componentSlot32();
    virtual void componentSlot33();
    virtual void componentSlot34();
    virtual void componentSlot35();
    virtual void componentSlot36();
    virtual void componentSlot37();
    virtual void componentSlot38();
    virtual void componentSlot39();
    virtual void componentSlot40();
    virtual void componentSlot41();
    virtual void componentSlot42();
    virtual void componentSlot43();
    virtual void componentSlot44();
    virtual int enabledChanged(int enabled);
    virtual void componentSlot46();
    virtual void componentSlot47();
    virtual void componentSlot48();

private:
    char m_4[16];
};

struct CRecorderJob {
    CRecorderJob();
    ~CRecorderJob();

    unsigned long long totalSpace;
    unsigned long long freeSpace;
    int m_16;
    int m_20;
};

class CPMMEMediaRecorderModelBase {
public:
    CPMMEMediaRecorderModelBase();
    virtual ~CPMMEMediaRecorderModelBase();
    virtual void modelSlot0();
    virtual void modelSlot1();
    virtual void modelSlot2();
    virtual void modelSlot3();
    virtual void updateContentFilter(int filter);
    virtual void modelSlot5();
    virtual void updatePath(const CPlaylistEntryList &path);
    virtual void modelSlot7();
    virtual void modelSlot8();
    virtual void updateDeleteProgress(int percent);
    virtual void updateDeleteState(int state);
    virtual void updateSpace(const CRecorderJob &job);
    virtual void modelSlot12();
    virtual void modelSlot13();
    virtual void modelSlot14();
    virtual void updateProgress(const SRecorderProgress &progress);
    virtual void sendMessage(const SRecorderMessage &message);
    virtual void updateVolume(const SRecorderVolumeInfo &volume);
    virtual void updateBrowseMode(const int &mode);
    virtual void modelSlot19();
    virtual void modelSlot20();
    virtual void modelSlot21();
    virtual void modelSlot22();
    virtual void modelSlot23();
    virtual void modelSlot24();
    virtual void modelSlot25();
    virtual void modelSlot26();
    virtual void modelSlot27();
    virtual void modelSlot28();
    virtual void modelSlot29();
    virtual void modelSlot30();
    virtual void modelSlot31();
    virtual void modelSlot32();
    virtual void modelSlot33();
    virtual void modelSlot34();
    virtual void modelSlot35();
    virtual void modelSlot36();
    virtual void modelSlot37();
    virtual void responseFreeSpace(const int &result, const unsigned long long &freeSpace, const int &tracks);
    virtual void modelSlot39();
    virtual void modelSlot40();
    void notify(unsigned id) __asm__("FUN_0918f940");
    const CMediaEntryList &media() const { return m_media; }
    const int &activeMediaID() const { return m_activeMediaID; }
    const int &folderSelected() const { return m_folderSelected; }
    const int *selectionPath() const { return m_selectionPath; }
    int findActiveMedia() const
    {
        for (int i = 0; i < m_media.size(); i++) {
            if ((unsigned)m_activeMediaID == m_media.entry(i).mediaID)
                return i;
        }
        return -1;
    }

protected:
    char m_4[0x90 - 4];
    CMediaEntryList m_media;
    int m_folderSelected;
    int m_192[2];
    int m_activeMediaID;
    int m_selectionPath[(0xfc - 0xcc) / 4];
    unsigned m_deleteProgress;
    char m_256[0x170 - 0x100];
    int m_deleteState;
    char m_372[0x1d4 - 0x174];
};

class CHddListener {
public:
    CHddListener();
    virtual ~CHddListener();
    virtual void hddSlot0();

private:
    char m_4[12];
};

class CRecorderServiceListener {
public:
    CRecorderServiceListener();
    virtual ~CRecorderServiceListener();
    virtual void recorderServiceSlot0();

private:
    char m_4[12];
};

class CMediaListObserver {
public:
    CMediaListObserver();
    virtual ~CMediaListObserver();
    virtual void mediaListSlot0();
    virtual void mediaListSlot1();
    virtual void setImporting(int importing);
    virtual void setImportBusy(int busy);
    virtual void setCoding(int coding);
    virtual void mediaListSlot5();
    virtual void mediaListSlot6();
    virtual void mediaListSlot7();

    void setImportTime(int time) __asm__("FUN_09193324");
    void setImportCount(int count) __asm__("FUN_091932f0");

protected:
    char m_4[0x6c - 4];
    int m_importRunning;
    char m_112[0x84 - 0x70];
};

class CPMMEMediaRecorderPresCtrl;

class CPMMEMediaRecorderDMSCtrl {
public:
    CPMMEMediaRecorderDMSCtrl(CPMMEMediaRecorderPresCtrl *owner);
    ~CPMMEMediaRecorderDMSCtrl();
    void reset(int all) __asm__("FUN_087a9368");
    void queryFreeSpace() __asm__("FUN_087a5b08");
    void startRip() __asm__("FUN_087a57ec");
    void select(int folderSelected, const int *path, const int *range, const unsigned long long *entryID,
                const int *contentType, int entry, const unsigned &source, int state) __asm__("FUN_087a8ee8");
    void deselect(int folderSelected, const int *path, const int *range, unsigned long long entryID,
                  const int *contentType, const unsigned &source, int entry) __asm__("FUN_087a7cd8");
    int markForDeletion(const unsigned long long *entryID, const int *contentType, int entry, const unsigned &source,
                        int add) __asm__("FUN_087a8494");
    void setCurrentFile(unsigned long long fileID) __asm__("FUN_087a5884");
    void setRunning(int running) __asm__("FUN_087a65e0");

private:
    char m_0[140];
};

class CPMMEMediaRecorderCopy : public CRecorderFolderCtrl {
public:
    CPMMEMediaRecorderCopy(CPMMEMediaBase *media, CPMMEMediaRecorderDMSCtrl *dms);
    ~CPMMEMediaRecorderCopy();

private:
    char m_4[1696];
};

class CRecorderListCtrl : public CRecorderFolderCtrl {
public:
    virtual void listCtrlSlot9();
    virtual void listCtrlSlot10();
    virtual void listCtrlSlot11();
    virtual void listCtrlSlot12();
    virtual void listCtrlSlot13();
    virtual void listCtrlSlot14();
    virtual void listCtrlSlot15();
    virtual void listCtrlSlot16();
    virtual void listCtrlSlot17();
    virtual void listCtrlSlot18();
    virtual void listCtrlSlot19();
    virtual void listCtrlSlot20();
    virtual void listCtrlSlot21();
    virtual void listCtrlSlot22();
    virtual void listCtrlSlot23();
    virtual void listCtrlSlot24();
    virtual void listCtrlSlot25();
    virtual void listCtrlSlot26();
};

class CRecorderListResponses {
public:
    virtual void responseSlot0();
    virtual void responseSlot1();
    virtual void responseSlot2();

    int m_4[3];
};

class CRecorderListDMSListener {
public:
    virtual void dmsSlot0();
    virtual void dmsSlot1();
    virtual void dmsSlot2();
    virtual void dmsSlot3();
    virtual void dmsSlot4();
    virtual void dmsSlot5();
    virtual void dmsSlot6();
    virtual void dmsSlot7();
    virtual void dmsSlot8();
    virtual void dmsSlot9();
    virtual void dmsSlot10();
    virtual void dmsSlot11();
    virtual void dmsSlot12();
    virtual void dmsSlot13();
};

class CRecorderListObserver {
public:
    virtual void observerSlot0();
};

class CPMMERecorderFolderList : public CRecorderListCtrl,
                                public CRecorderListResponses,
                                public CRecorderListDMSListener,
                                public CRecorderListObserver {
public:
    CPMMERecorderFolderList(CPMMEMediaBase *media, int browseMode);
    ~CPMMERecorderFolderList() {}

    int m_1c[91];
};

class CRecorderDeleteSelection {
public:
    CRecorderDeleteSelection();

    int m_0[5];
};

class CPMMEMediaRecorderDelete : public CPMMERecorderFolderList {
public:
    CPMMEMediaRecorderDelete(CPMMEMediaBase *media, int browseMode);
    ~CPMMEMediaRecorderDelete();
    void updateAfterFileSelection(const unsigned long long *entryID, int contentType) __asm__("FUN_087a3984");
    void updateAfterFolderSelection(const unsigned long long *entryID, const int *path, int isRange, int add) __asm__("FUN_087a3d00");

private:
    int m_selectedCount;
    int m_totalCount;
    long long m_selectedFiles;
    long long m_selectedFolders;
    long long m_selectedTracks;
    long long m_totalFiles;
    long long m_totalTracks;
    int m_1b8;
    int m_1bc;
    CRecorderDeleteSelection m_selection;
    int m_1d4;
    int m_1d8;
    int m_1dc;
    CPlaylistEntryList m_path;
};

class CPMMESyncClient : public CRecorderFolderCtrl {
public:
    CPMMESyncClient(CPMMEMediaBase *media);
    ~CPMMESyncClient();

private:
    char m_4[8];
};

class CPMMEDirectedSyncCtrl : public CRecorderFolderCtrl {
public:
    CPMMEDirectedSyncCtrl(CPMMEMediaBase *media);
    ~CPMMEDirectedSyncCtrl();

private:
    char m_4[1376];
};

class CPMMEFolderBrowser : public CRecorderFolderCtrl {
public:
    CPMMEFolderBrowser(CPMMEMediaBase *media, const int &browseMode);
    ~CPMMEFolderBrowser();

private:
    char m_4[1772];
};

class CPMMEFolderSelection {
public:
    CPMMEFolderSelection(CPMMEMediaRecorderPresCtrl *owner);
    ~CPMMEFolderSelection();

private:
    char m_0[52];
};

class CPMMESyncMachine {
public:
    CPMMESyncMachine(const CHBString &name, CPMMEMediaRecorderPresCtrl *owner);
    ~CPMMESyncMachine();
    void cancel(const int &reason) __asm__("FUN_087a0d98");

private:
    char m_0[180];
};

class CPlaybackModeList {
public:
    CPlaybackModeList();
    ~CPlaybackModeList();

private:
    char m_0[28];
};

struct SRecorderEntry {
    SRecorderEntry() {}
    SRecorderEntry(unsigned long long id, int state) : fileID(id), status(state) {}
    unsigned long long fileID;
    int status;
};

class CRecorderEntryList {
public:
    CRecorderEntryList(int capacity);
    ~CRecorderEntryList();
    void resize(int count, const SRecorderEntry &fill) __asm__("FUN_08779e54");
    const int &count() const { return m_size; }
    void append(const SRecorderEntry &entry) __asm__("FUN_08779120");
    void remove(int first, int last) __asm__("FUN_08778644");
    SRecorderEntry &operator[](int i) __asm__("FUN_08777cb0");
    SRecorderEntry &back() __asm__("FUN_08777ce8");
    int size() const { return m_size; }
    void clear()
    {
        SRecorderEntry fill;
        memset(&fill, 0, sizeof(fill));
        resize(0, fill);
    }

private:
    int m_size;
    char m_4[20];
};


class CRecorderRequests {
public:
    CRecorderRequests();
    ~CRecorderRequests();
    void clearCopy() __asm__("FUN_087a4b3c");
    void clearImport() __asm__("FUN_087a4bac");
    void repeat() __asm__("FUN_087a4b6a");
    void setAborted() __asm__("FUN_087a4c1e");
    void clearAborted() __asm__("FUN_087a4c30");
    void clearSuspended() __asm__("FUN_087a4c42");
    void setStopped() __asm__("FUN_087a4c78");
    void clearStopped() __asm__("FUN_087a4c8a");
    void setSyncing() __asm__("FUN_087a4c54");
    void clearSyncing() __asm__("FUN_087a4c66");
    void selectForImport() __asm__("FUN_087a4b56");
    void selectForDelete() __asm__("FUN_087a4bc6");
    void requestSpace() __asm__("FUN_087a4c9c");
    void clearCapacityRequest() __asm__("FUN_087a4cd2");
    int isDeletePending() const { return (m_deleteFlags >> 1) & 1; }
    int isSpaceRequested() const { return m_spaceRequested; }
    int isCapacityRequested() const { return m_capacityRequested; }
    void beginDelete() __asm__("FUN_087a4bda");
    void abortImport() __asm__("FUN_087a4b98");
    void abortDelete() __asm__("FUN_087a4c0a");
    int isDeleting() const { return (m_deleteFlags >> 2) & 1; }
    int isSyncing() const { return m_syncing; }
    int isPending() const { return (m_flags >> 1) & 1; }
    int isImporting() const { return (m_flags >> 2) & 1; }
    int isAborted() const { return m_aborted; }
    int isSuspended() const { return m_suspended; }
    int isUserAbort() const { return m_userAbort; }
    int isStopped() const { return m_stopped; }
    int hasFolder() const { return m_folder; }

private:
    int m_0;
    int m_folder;
    unsigned short m_flags;
    unsigned short m_deleteFlags;
    int m_aborted;
    int m_suspended;
    int m_userAbort;
    int m_syncing;
    int m_stopped;
    int m_spaceRequested;
    int m_capacityRequested;
};

class CSyncRequest {
public:
    CSyncRequest();
    ~CSyncRequest();
    CSyncRequest &operator=(const CSyncRequest &request) __asm__("FUN_0918c662");
    int isRunning() const { return (m_state >> 1) & 1; }
    int isIdle() const { return !((m_state >> 1) & 1); }
    unsigned state() const { return m_state; }
    unsigned long long mediaID() const { return m_mediaID; }

    unsigned long long m_mediaID;
    unsigned m_state;

private:
    int m_12[2];
};

class CPMMEMediaRecorderPresCtrl : public CHBComponentBase,
                                   public CPMMEMediaRecorderModelBase,
                                   public CPMMEMediaBase,
                                   public CDriveControlListener,
                                   public CHddListener,
                                   public CRecorderServiceListener,
                                   public CMediaListObserver,
                                   public CSPHPersistenceClientBase {
public:
    CPMMEMediaRecorderPresCtrl();
    virtual ~CPMMEMediaRecorderPresCtrl();
    void requestSetActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID) __asm__("FUN_08778ab4");
    void startImport() __asm__("FUN_08779edc");
    void responseMarkedCapacity(const int &isAllSelected) __asm__("FUN_0877510c");
    void continueDeleting() __asm__("FUN_0877527c");
    void onMediaStoreEvent(const SMediaStoreEvent &event) __asm__("FUN_08775c34");
    void clearImportQueue(int isShuttingDown) __asm__("FUN_08775e24");
    void setPowerState(int isOn) __asm__("FUN_08775dac");
    void requestAddSelection(const int &add, const int &range, const int &mode, const unsigned long long &entryID,
                             const int &contentType) __asm__("FUN_087745fc");
    void onEntryInfo(const SRecorderEntryInfo &info) __asm__("FUN_087786b4");
    void updateMediaFlags() __asm__("FUN_08777b74");
    void onHddNotification(const SMediaStoreEvent &event) __asm__("FUN_08777d48");
    void startListening() __asm__("FUN_08774a70");
    void stopListening() __asm__("FUN_08774b60");
    void requestSetEnable(const int &enable) __asm__("FUN_08774be0");
    void responseReadInt(int nameSpace, long long key, int value, const int &error) __asm__("FUN_087741ac");
    void onImportNotification(const SImportNotification &notification) __asm__("FUN_087792cc");

private:
    CPMMEMediaRecorderPresCtrl *self() __asm__("FUN_08774128") __attribute__((const));
    void showProgress(int percent, int update) __asm__("FUN_0877431c");
    void responseCapacity(const int &result, const unsigned long long &freeSpace, const int &isAllSelected) __asm__("FUN_08774dac");
    void removeDeletedFiles() __asm__("FUN_08775208");
    unsigned long long hddMediaID() __asm__("FUN_08775bf8");
    int hasNextRequest() __asm__("FUN_08775fc4");
    void importNext() __asm__("FUN_087753f0");
    void updateImportStatus(unsigned long long fileID, int status) __asm__("FUN_0877913c");
    void doPostProcessing(int step, const int &job) __asm__("FUN_08776270");
    void clearSelection() __asm__("FUN_087760cc");
    void clearDeleteSelection() __asm__("FUN_087760e8");
    void fileDone()
    {
        m_doneTracks++;
        if (m_doneTracks >= m_totalTracks)
            showProgress(75, 0);
        else
            showProgress(m_doneTracks * 75 / m_totalTracks, 0);
    }
    void setFolderCtrl(CRecorderFolderCtrl *ctrl)
    {
        if (ctrl != m_folderCtrl && ((m_folderCtrl != 0) & (ctrl != 0)) != 0) {
            m_folderCtrl->setEnabled(0);
            ctrl->setEnabled(1);
            m_folderCtrl = ctrl;
        }
    }

    CRecorderImport *m_import;
    CRecorderHdd *m_hdd;
    CRecorderService *m_service;
    CPMMEMediaRecorderDMSCtrl m_dms;
    CPMMEMediaRecorderCopy m_copy;
    CPMMEMediaRecorderDelete m_delete;
    CPMMESyncClient m_syncClient;
    CPMMEDirectedSyncCtrl m_directedSync;
    CPMMEFolderBrowser m_browser;
    CRecorderFolderCtrl *m_folderCtrl;
    CPMMEFolderSelection m_selection;
    CPMMESyncMachine m_syncMachine;
    CPlaybackModeList m_modes;
    CPlaylistEntryList m_path;
    int m_entry;
    unsigned long long m_destinationMediaID;
    CHBString m_folderName;
    int m_addToSelection;
    int m_range;
    int m_selectionMode;
    unsigned long long m_entryID;
    int m_contentType;
    unsigned long long m_importFolder;
    int m_deleteFolder;
    unsigned long long m_freeSpace;
    unsigned long long m_estimatedSpace;
    int m_volumeChecked;
    CRecorderEntryList m_entries;
    SRecorderProgress m_progress;
    unsigned long long m_totalTracks;
    unsigned long long m_doneTracks;
    unsigned long long m_totalDeletes;
    unsigned long long m_doneDeletes;
    unsigned m_syncTime;
    int m_contentFilter;
    int m_browseMode;
    int m_importTracks;
    int m_importPhase;
    int m_deletePhase;
    int m_importPending;
    int m_deletePending;
    CRecorderJob m_job;
    CRecorderRequests m_requests;
    CSyncRequest m_syncRequest;
    SActiveMedia m_pendingMedia;
};

#endif
