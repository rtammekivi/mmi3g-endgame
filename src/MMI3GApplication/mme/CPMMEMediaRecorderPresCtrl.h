#ifndef CPMMEMEDIARECORDERPRESCTRL_H
#define CPMMEMEDIARECORDERPRESCTRL_H

#pragma interface

#include "CPMMEPresCtrlParts.h"

class CHBTrace;

extern "C" void *memset(void *s, int c, unsigned n);

enum { IMPORT_STATE_NONE, IMPORT_STATE_RUNNING, IMPORT_STATE_DONE, IMPORT_STATE_FAILED };

struct SActiveMedia {
    SActiveMedia();
    ~SActiveMedia();
    unsigned long long deviceID;
    unsigned mediaID;
    int m_12;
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
    unsigned long long tracks;
    CHBString name;
    int m_12[4];
    int state;
    unsigned long long totalTracks;
    unsigned long long doneTracks;
    int m_48[5];
    int contentFilter;
    int browseMode;
    int m_76[5];
};

class CRecorderImport {
public:
    void setNames(const CHBString &artist, const CHBString &title) __asm__("FUN_0845c158");
    void setFormat(const unsigned long long &format) __asm__("FUN_0845bf6c");
    void setDestination(const unsigned long long &mediaID, const CHBString &folder, const int &mode) __asm__("FUN_0845bec4");

    struct SDestination {
        unsigned long long mediaID;
        int m_8[2];
        CHBString folder;
        int mode;
    };
    char m_0[0x98];
    SDestination destination;
    char m_176[0xcc - 0xb0];
    int destinationState;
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
    virtual void componentSlot10();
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
    virtual void componentSlot45();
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
    virtual void modelSlot9();
    virtual void modelSlot10();
    virtual void modelSlot11();
    virtual void modelSlot12();
    virtual void modelSlot13();
    virtual void modelSlot14();
    virtual void updateProgress(const SRecorderProgress &progress);
    virtual void modelSlot16();
    virtual void modelSlot17();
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
    char m_204[0x1d4 - 0xcc];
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
    virtual void mediaListSlot2();
    virtual void mediaListSlot3();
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
    void startRip() __asm__("FUN_087a57ec");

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
    int m_0[3];
};

class CRecorderEntryList {
public:
    ~CRecorderEntryList();
    void resize(int count, const SRecorderEntry &fill) __asm__("FUN_08779e54");
    void clear()
    {
        SRecorderEntry fill;
        memset(&fill, 0, sizeof(fill));
        resize(0, fill);
    }

private:
    char m_0[24];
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
    int isPending() const { return (m_flags >> 1) & 1; }
    int hasFolder() const { return m_folder; }

private:
    int m_0;
    int m_folder;
    unsigned short m_flags;
    char m_10[30];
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

private:
    void showProgress(int percent, int update) __asm__("FUN_0877431c");
    int hasNextRequest() __asm__("FUN_08775fc4");
    void importNext() __asm__("FUN_087753f0");
    void setFolderCtrl(CRecorderFolderCtrl *ctrl)
    {
        if (ctrl != m_folderCtrl && (m_folderCtrl != 0) & (ctrl != 0)) {
            m_folderCtrl->setEnabled(0);
            ctrl->setEnabled(1);
            m_folderCtrl = ctrl;
        }
    }

    CRecorderImport *m_import;
    char m_820[8];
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
    char m_6676[52];
    int m_volumeChecked;
    CRecorderEntryList m_entries;
    SRecorderProgress m_progress;
    CRecorderJob m_job;
    CRecorderRequests m_requests;
    CSyncRequest m_syncRequest;
    SActiveMedia m_pendingMedia;
};

#endif
