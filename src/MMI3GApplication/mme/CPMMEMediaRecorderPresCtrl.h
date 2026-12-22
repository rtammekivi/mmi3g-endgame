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

struct SRecorderProgress {
    ~SRecorderProgress();
    unsigned long long fileID;
    CHBString name;
    int m_12[4];
    int state;
    unsigned long long totalTracks;
    unsigned long long doneTracks;
    unsigned long long totalDeletes;
    unsigned long long doneDeletes;
    unsigned syncTime;
    int contentFilter;
    int browseMode;
    int m_76[5];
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

class CRecorderHdd {
public:
    void addListener(unsigned event, CHddListener *listener) __asm__("FUN_0852bd30");
};

class CRecorderService {
public:
    void addListener(unsigned event, CRecorderServiceListener *listener) __asm__("FUN_0918a18c");
    int requestSync(CRecorderServiceListener *listener, const int &job) __asm__("FUN_0918a208");
};

class CHBComponentBase {
public:
    virtual ~CHBComponentBase();
    virtual void componentSlot0();
    virtual void componentSlot1();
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

class CPMMEMediaRecorderModelBase {
public:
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
    virtual void modelSlot11();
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
    virtual void modelSlot38();
    virtual void modelSlot39();
    virtual void modelSlot40();
    void notify(unsigned id) __asm__("FUN_0918f940");
    const CMediaEntryList &media() const { return m_media; }
    const int &activeMediaID() const { return m_activeMediaID; }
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
    char m_188[0xc8 - 0x90 - sizeof(CMediaEntryList)];
    int m_activeMediaID;
    char m_204[0xfc - 0xcc];
    unsigned m_deleteProgress;
    char m_256[0x170 - 0x100];
    int m_deleteState;
    char m_372[0x1d4 - 0x174];
};

class CHddListener {
public:
    virtual ~CHddListener();
    virtual void hddSlot0();

private:
    char m_4[12];
};

class CRecorderServiceListener {
public:
    virtual ~CRecorderServiceListener();
    virtual void recorderServiceSlot0();

private:
    char m_4[12];
};

class CMediaListObserver {
public:
    virtual ~CMediaListObserver();
    virtual void mediaListSlot0();
    virtual void mediaListSlot1();
    virtual void setImporting(int importing);
    virtual void setImportBusy(int busy);
    virtual void mediaListSlot4();
    virtual void mediaListSlot5();
    virtual void mediaListSlot6();
    virtual void mediaListSlot7();

protected:
    char m_4[0x6c - 4];
    int m_importRunning;
    char m_112[0x84 - 0x70];
};

class CPMMEMediaRecorderDMSCtrl {
public:
    ~CPMMEMediaRecorderDMSCtrl();
    void reset(int all) __asm__("FUN_087a9368");
    void queryFreeSpace() __asm__("FUN_087a5b08");
    void startRip() __asm__("FUN_087a57ec");
    void setCurrentFile(unsigned long long fileID) __asm__("FUN_087a5884");
    void setRunning(int running) __asm__("FUN_087a65e0");

private:
    char m_0[140];
};

class CPMMEMediaRecorderCopy : public CRecorderFolderCtrl {
public:
    ~CPMMEMediaRecorderCopy();

private:
    char m_4[1696];
};

class CPMMEMediaRecorderDelete : public CRecorderFolderCtrl {
public:
    ~CPMMEMediaRecorderDelete();

private:
    char m_4[516];
};

class CPMMESyncClient : public CRecorderFolderCtrl {
public:
    ~CPMMESyncClient();

private:
    char m_4[8];
};

class CPMMEDirectedSyncCtrl : public CRecorderFolderCtrl {
public:
    ~CPMMEDirectedSyncCtrl();

private:
    char m_4[1376];
};

class CPMMEFolderBrowser : public CRecorderFolderCtrl {
public:
    ~CPMMEFolderBrowser();

private:
    char m_4[1772];
};

class CPMMEFolderSelection {
public:
    ~CPMMEFolderSelection();

private:
    char m_0[52];
};

class CPMMESyncMachine {
public:
    ~CPMMESyncMachine();
    void cancel(const int &reason) __asm__("FUN_087a0d98");

private:
    char m_0[180];
};

class CPlaybackModeList {
public:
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
    ~CRecorderEntryList();
    void resize(int count, const SRecorderEntry &fill) __asm__("FUN_08779e54");
    void append(const SRecorderEntry &entry) __asm__("FUN_08779120");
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

class CRecorderJob {
public:
    ~CRecorderJob();

private:
    char m_0[24];
};

class CRecorderRequests {
public:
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
    int m_32[2];
};

class CSyncRequest {
public:
    ~CSyncRequest();
    int isRunning() const { return (m_state >> 1) & 1; }
    int isIdle() const { return !((m_state >> 1) & 1); }
    unsigned state() const { return m_state; }

private:
    int m_0[2];
    unsigned m_state;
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
    virtual ~CPMMEMediaRecorderPresCtrl();
    void requestSetActiveMedia(const unsigned long long &deviceID, const unsigned &mediaID) __asm__("FUN_08778ab4");
    void startImport() __asm__("FUN_08779edc");
    void responseMarkedCapacity(const int &isAllSelected) __asm__("FUN_0877510c");
    void continueDeleting() __asm__("FUN_0877527c");
    void onMediaStoreEvent(const SMediaStoreEvent &event) __asm__("FUN_08775c34");
    void clearImportQueue(int isShuttingDown) __asm__("FUN_08775e24");
    void startListening() __asm__("FUN_08774a70");
    void stopListening() __asm__("FUN_08774b60");
    void requestSetEnable(const int &enable) __asm__("FUN_08774be0");
    void onImportNotification(const SImportNotification &notification) __asm__("FUN_087792cc");

private:
    void showProgress(int percent, int update) __asm__("FUN_0877431c");
    void responseCapacity(const int &result, const unsigned long long &freeSpace, const int &isAllSelected) __asm__("FUN_08774dac");
    void removeDeletedFiles() __asm__("FUN_08775208");
    unsigned long long importFreeSpace() const { return m_importFreeSpace; }
    unsigned long long deleteFreeSpace() const { return m_deleteFreeSpace; }
    unsigned long long hddMediaID() __asm__("FUN_08775bf8");
    int hasNextRequest() __asm__("FUN_08775fc4");
    void importNext() __asm__("FUN_087753f0");
    void updateImportStatus(unsigned long long fileID, int status) __asm__("FUN_0877913c");
    void doPostProcessing(int step, const int &job) __asm__("FUN_08776270");
    void clearSelection() __asm__("FUN_087760cc");
    void clearDeleteSelection() __asm__("FUN_087760e8");
    void fileDone()
    {
        m_progress.doneTracks++;
        if (m_progress.doneTracks >= m_progress.totalTracks)
            showProgress(75, 0);
        else
            showProgress(m_progress.doneTracks * 75 / m_progress.totalTracks, 0);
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
    int m_hasCapacity;
    char m_6680[20];
    unsigned long long m_importFolder;
    int m_deleteFolder;
    unsigned long long m_deleteFreeSpace;
    unsigned long long m_importFreeSpace;
    int m_volumeChecked;
    CRecorderEntryList m_entries;
    SRecorderProgress m_progress;
    CRecorderJob m_job;
    CRecorderRequests m_requests;
    CSyncRequest m_syncRequest;
    SActiveMedia m_pendingMedia;
};

#endif
