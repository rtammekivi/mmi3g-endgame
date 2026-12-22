#ifndef CPMMEMEDIARECORDERPRESCTRL_H
#define CPMMEMEDIARECORDERPRESCTRL_H

#pragma interface

#include "CPMMEPresCtrlParts.h"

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
    virtual void modelSlot4();
    virtual void modelSlot5();
    virtual void modelSlot6();
    virtual void modelSlot7();
    virtual void modelSlot8();
    virtual void modelSlot9();
    virtual void modelSlot10();
    virtual void modelSlot11();
    virtual void modelSlot12();
    virtual void modelSlot13();
    virtual void modelSlot14();
    virtual void modelSlot15();
    virtual void modelSlot16();
    virtual void modelSlot17();
    virtual void modelSlot18();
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

private:
    char m_4[464];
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

private:
    char m_4[128];
};

class CPMMEMediaRecorderDMSCtrl {
public:
    ~CPMMEMediaRecorderDMSCtrl();

private:
    char m_0[140];
};

class CPMMEMediaRecorderCopy {
public:
    ~CPMMEMediaRecorderCopy();

private:
    char m_0[1700];
};

class CPMMEMediaRecorderDelete {
public:
    ~CPMMEMediaRecorderDelete();

private:
    char m_0[520];
};

class CPMMESyncClient {
public:
    ~CPMMESyncClient();

private:
    char m_0[12];
};

class CPMMEDirectedSyncCtrl {
public:
    ~CPMMEDirectedSyncCtrl();

private:
    char m_0[1380];
};

class CPMMEFolderBrowser {
public:
    ~CPMMEFolderBrowser();

private:
    char m_0[1780];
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

class CPlaylistEntryList {
public:
    ~CPlaylistEntryList();

private:
    char m_0[40];
};

class CRecorderEntryList {
public:
    ~CRecorderEntryList();

private:
    char m_0[24];
};

class CRecorderProgress {
public:
    ~CRecorderProgress();

private:
    char m_0[96];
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

private:
    char m_0[40];
};

class CSyncRequest {
public:
    ~CSyncRequest();

private:
    char m_0[20];
};

class CRecorderCapacity {
public:
    ~CRecorderCapacity();

private:
    char m_0[16];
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

private:
    char m_816[12];
    CPMMEMediaRecorderDMSCtrl m_dms;
    CPMMEMediaRecorderCopy m_copy;
    CPMMEMediaRecorderDelete m_delete;
    CPMMESyncClient m_syncClient;
    CPMMEDirectedSyncCtrl m_directedSync;
    CPMMEFolderBrowser m_browser;
    CPMMEFolderSelection m_selection;
    CPMMESyncMachine m_syncMachine;
    CPlaybackModeList m_modes;
    CPlaylistEntryList m_path;
    char m_6660[12];
    CHBString m_folderName;
    char m_6676[56];
    CRecorderEntryList m_entries;
    CRecorderProgress m_progress;
    CRecorderJob m_job;
    CRecorderRequests m_requests;
    CSyncRequest m_syncRequest;
    CRecorderCapacity m_capacity;
};

#endif
