#ifndef CPMMEBASEDBLCTRL_H
#define CPMMEBASEDBLCTRL_H

#include "CMediaQuery.h"

typedef unsigned long long uint64;

class CDmsStringList {
public:
    CDmsStringList();
    ~CDmsStringList();
    void clear() __asm__("FUN_0806e1c4");
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

class CDmsParameterList {
public:
    CDmsParameterList();
    ~CDmsParameterList();
    const uint64 &operator[](int i) const __asm__("FUN_08788888");
    void append(const uint64 &value) __asm__("FUN_08789b58");
    void resize(int count, const uint64 &value) __asm__("FUN_087d1cac");
    void clear() { resize(0, uint64()); }
    int size() const { return count; }

private:
    int count;
    int m_4[4];
};

struct SDmsClientView {
    SDmsClientView();
    SDmsClientView(uint64 id, int a, int root, int b, int parameters, CHBString c, CHBString d,
                   CHBString e, CHBString count, CHBString select, CHBString skipFolder,
                   CHBString f, CHBString folderPathSelect, CHBString tableName, CHBString g,
                   CHBString parameterName, int h);
    int isValid() const __asm__("FUN_087d190e");
    int getRootView() const __asm__("FUN_087d192e");

    uint64 viewId;
    int m_8;
    int rootView;
    int m_16;
    int parameterCount;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString countCommand;
    CHBString selectCommand;
    CHBString skipFolderCommand;
    CHBString m_48;
    CHBString folderPathCommand;
    CHBString table;
    CHBString m_60;
    CMediaResultSet *pathResult;
    CMediaResultSet *countResult;
    CMediaResultSet *selectResult;
    CMediaResultSet *previousFolderResult;
    CMediaResultSet *nextFolderResult;
    int m_84;
    CDmsStringList m_88;
    CDmsParameterList parameters;
    CFolderPath folderPath;
    int m_164;
};

class CDmsClientViewList {
public:
    SDmsClientView *&at(int i) __asm__("FUN_0805f3e4");

    int count;

private:
    int m_4[3];
};

class CDmsClientViews {
public:
    SDmsClientView &at(int viewMode) __asm__("FUN_087d1b98");
    int count() const __asm__("FUN_087d193e");
    SDmsClientView &find(CMediaResultSet *result) __asm__("FUN_087d1abc");

private:
    CDmsClientViewList m_views;
    SDmsClientView m_invalid;
};

class CPMediaSourceKey {
public:
    CPMediaSourceKey();
    ~CPMediaSourceKey();
    uint64 deviceId;
    int mediaId;
};

struct SActiveMedia {
    uint64 deviceId;
    uint64 mediaId;
    uint64 m_16;
    uint64 entryId;
    uint64 m_32;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    CHBString filename;
    CHBString m_60;
    CFolderPath folderPath;
};

struct SDetailInfo {
    SDetailInfo();
    uint64 entryId;
    CHBString name;
    int type;
    CHBString displayName;
    uint64 m_20;
    uint64 m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    uint64 m_64;
    uint64 m_72;
    uint64 m_80;
    int m_88;
};

class CPlaybackModeList;
struct SMediastoreModel;

class CPMMEDBLListener {
public:
    virtual ~CPMMEDBLListener();
    virtual void listenerSlot2();
    virtual void listenerSlot3();
    virtual void listenerSlot4();
    virtual void onActiveSource(const CPMediaSourceKey &source);
    virtual void onFolderPath(const CFolderPath &folderPath);
    virtual void onEntryCount(int count);
    virtual void listenerSlot8(int value);
    virtual void listenerSlot9();
    virtual void listenerSlot10();
    virtual void listenerSlot11();
    virtual void listenerSlot12();
    virtual void listenerSlot13();
    virtual void onEntryList(const CPlaylistEntryList &entries, const int &start);
    virtual void onDetailInfo(const SDetailInfo &detail);
    virtual void listenerSlot16();
    virtual void onRating(const uint64 &entryId, const int &rating);
    virtual void listenerSlot18();
    virtual void listenerSlot19();
    virtual void setFolderForSetTrack(const long long &entryId, const long long &rootMode, const CHBString &filename,
                                      const CFolderPath &folderPath, const long long &position);
    virtual void listenerSlot21();
    virtual void setPlaybackFolderPath(const CFolderPath &folderPath, const CHBString &filename, const long long &sampleRate,
                                       const long long &entryId, int a);
    virtual void setDeviceIsReadyForPlayback(const long long &entryId, const long long &rootMode, const CHBString &filename,
                                             const CFolderPath &folderPath, const long long &position);
    virtual void onSyncForced(const uint64 &mediaId, int forced);
    virtual void listenerSlot25();
    virtual void updateFolderEmpty(const int &empty);
    virtual void listenerSlot27();
    virtual void listenerSlot28();
    virtual void listenerSlot29();
    virtual void listenerSlot30();
    virtual void listenerSlot31();
    virtual const CPlaybackModeList &playbackModes();
};

class CPMMEPlayer {
public:
    void playFile(int mediaId, int position, const CHBString &filename) __asm__("FUN_0918d7c0");
    void setActiveMedia(uint64 deviceId, int enabled, uint64 mediaId, int a, const int &b) __asm__("FUN_0918d768");
};

class CMediaDMSListener {
public:
    virtual ~CMediaDMSListener();
    virtual void dmsListenerSlot2();
    virtual void dmsListenerSlot3();
    virtual void dmsListenerSlot4();
    virtual void dmsListenerSlot5();
    virtual void dmsListenerSlot6();
    virtual void dmsListenerSlot7();
    virtual void dmsListenerSlot8();
    virtual void dmsListenerSlot9();
    virtual void dmsListenerSlot10();
    virtual void dmsListenerSlot11();
    virtual void dmsListenerSlot12();
    virtual void dmsListenerSlot13();
};

class CPMMEDBLCtrlInterface {
public:
    virtual ~CPMMEDBLCtrlInterface();
    virtual void ctrlSlot2(const int &active);
    virtual void ctrlSlot3();
    virtual void getPlaybackFolderPath(const uint64 &entryId);
    virtual void ctrlSlot5();
    virtual void ctrlSlot6();
    virtual void requestFolderPath(const CFolderPath &folderPath);
    virtual void setActiveMedia(const SActiveMedia &media);
    virtual void ctrlSlot9();
    virtual void requestList(const uint64 &entryId, const int &contentType, const int &index, const int &count);
    virtual void setRating(const uint64 &entryId, const int &rating);
    virtual void ctrlSlot12();
    virtual void ctrlSlot13();
    virtual void skipFolder(const CFolderPath &folderPath, const uint64 &entryId, int backwards);
    virtual void ctrlSlot15();
    virtual void ctrlSlot16();
    virtual void ctrlSlot17();
    virtual void ctrlSlot18();
    virtual void ctrlSlot19();
    virtual void ctrlSlot20();
    virtual void ctrlSlot21();
    virtual void valuesChanged(CMediaResultSet *result);
    virtual void ctrlSlot23();
    virtual void ctrlSlot24();
    virtual void ctrlSlot25();
    virtual void ctrlSlot26();
};

class CPMMEDBLCtrlTimer {
public:
    virtual ~CPMMEDBLCtrlTimer();
    virtual void onTimer();

private:
    int m_4[3];
};

class CPMMEDBLCtrlObserver {
public:
    virtual ~CPMMEDBLCtrlObserver();
    virtual void onUpdate();

private:
    int m_4[3];
};

class CPMMEBaseDBLCtrl : public CPMMEDBLCtrlInterface,
                         public CPMMEDBLCtrlTimer,
                         public CMediaDMSListener,
                         public CPMMEDBLCtrlObserver {
public:
    CPMMEBaseDBLCtrl();
    virtual ~CPMMEBaseDBLCtrl();
    virtual void getPlaybackFolderPath(const uint64 &entryId) __asm__("FUN_087d46d4");
    virtual void requestFolderPath(const CFolderPath &folderPath) __asm__("FUN_087d506c");
    virtual void setActiveMedia(const SActiveMedia &media) __asm__("FUN_087d4058");
    virtual void requestList(const uint64 &entryId, const int &contentType, const int &index, const int &count)
        __asm__("FUN_087d5150");
    virtual void setRating(const uint64 &entryId, const int &rating) __asm__("FUN_087d4c58");
    virtual void skipFolder(const CFolderPath &folderPath, const uint64 &entryId, int backwards) __asm__("FUN_087d5408");
    virtual void valuesChanged(CMediaResultSet *result) __asm__("FUN_087d4790");

    int requestDBLCtrl(const CFolderPath &folderPath) __asm__("FUN_087d4db8");
    void requestViewList(const uint64 &entryId, const int &contentType, const int &index, const int &count)
        __asm__("FUN_087a4420");
    void vcSelectFirstFid(CMediaResultSet *result) __asm__("FUN_087d457c");
    void getFolderPathFromEntryId(uint64 entryId, CMediaResultSet *&query, int rootView) __asm__("FUN_087d43f0");
    void vcSelectFullPathLib() __asm__("FUN_087d24d8");
    void vcSelectDetailInfo(CMediaResultSet *result) __asm__("FUN_087d29d4");
    void vcSelectFolderPath(CMediaResultSet *result) __asm__("FUN_087d3580");
    void vcSelectList(CMediaResultSet *result, SDmsClientView &view) __asm__("FUN_087d3ae4");
    int viewModeOf(const CFolderPath &folderPath) __asm__("FUN_087d3148");
    void skipRootFolder(int rootView, int backwards) __asm__("FUN_087d2414");
    void updateCurrentDB() __asm__("FUN_087d3f64");
    void releaseQuery(CMediaResultSet *&query) __asm__("FUN_0879cea0");

protected:
    CMediaDMSFacade *m_dms;
    SMediastoreModel *m_mediastore;
    CPMMEPlayer *m_player;
    CPMMEDBLListener *m_listener;
    CDmsClientViews m_views;
    int m_viewMode;
    int m_rootMode;
    int m_active;
    SActiveMedia m_media;
    int m_isRecorder;
    int m_playbackPathRequested;
    int m_isBackupPresent;
    CMediaResultSet *m_fullPathLibQuery;
    CMediaResultSet *m_detailInfoQuery;
    CMediaResultSet *m_folderPathQuery;
    CMediaResultSet *m_skipFolderPathQuery;
    CMediaResultSet *m_firstFidQuery;
    CMediaResultSet *m_firstFidPathQuery;
};

#endif
