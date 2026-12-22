#ifndef CPMMEFOLDERSELECTS_H
#define CPMMEFOLDERSELECTS_H

#include "CMediaQuery.h"

class CPMMEFolderSelects {
public:
    CPMMEFolderSelects(const CHBString &trackTable, const CHBString &folderTable);
    virtual ~CPMMEFolderSelects();
    virtual void setMedia(int mediaId);
    virtual void selectsSlot3();
    virtual void selectsSlot4();
    virtual void selectsSlot5();
    virtual void selectsSlot6();
    virtual CPlaylistEntryList *selectFolders(const int &mediaId);
    virtual int setMediaId(const int &mediaId);
    virtual CMediaResultSet *selectCountTracks();
    virtual CMediaResultSet *selectCountFolders();
    virtual CMediaResultSet *selectFoldersInFolder(const int &start, const int &count);
    virtual int executeCreateTrackTemp();
    virtual int onTableChanged(const CHBString &table);
    virtual void syncState(const unsigned long long &state);
    virtual void selectsSlot15();

protected:
    long long m_4;
    const CHBString &m_trackTable;
    const CHBString &m_folderTable;
};

class CPMMEFolderSelectsDMS : public CPMMEFolderSelects {
public:
    CPMMEFolderSelectsDMS();
    virtual ~CPMMEFolderSelectsDMS();

protected:
    CMediaSourceKey m_source;
    CFolderPath m_folderPath;
    CMediaDMSListener *m_listener;
    CMediaDMSFacade *m_dms;
};

class CPMMEFolderSelectsPlaylistData : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsPlaylistData();
    virtual ~CPMMEFolderSelectsPlaylistData();
    virtual CMediaResultSet *selectCountTracks() __asm__("FUN_087d6b64");
    virtual CMediaResultSet *selectCountFolders() __asm__("FUN_087d68b4");
    virtual int executeCreateTrackTemp() __asm__("FUN_087d6c7c");
};

class CPMMEFolderSelectsPlaylistList : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsPlaylistList();
    virtual ~CPMMEFolderSelectsPlaylistList();
    virtual CMediaResultSet *selectCountTracks() __asm__("FUN_087d7174");
    virtual CMediaResultSet *selectCountFolders() __asm__("FUN_087d7220");
    virtual CMediaResultSet *selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087d733c");
    virtual int executeCreateTrackTemp() __asm__("FUN_087d752c");
};

class CPMMEFolderSelectsContent : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsContent();
    virtual ~CPMMEFolderSelectsContent();
    virtual CMediaResultSet *selectCountTracks() __asm__("FUN_087dafe4");
    virtual CMediaResultSet *selectCountFolders() __asm__("FUN_087dae4c");
    virtual CMediaResultSet *selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087da8c8");
    virtual int executeCreateTrackTemp() __asm__("FUN_087daab0");

private:
    unsigned m_contentType;
};

class CPMMEFolderSelectsNormal : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsNormal();
    virtual ~CPMMEFolderSelectsNormal();
    virtual CMediaResultSet *selectCountTracks() __asm__("FUN_087db5d8");
    virtual CMediaResultSet *selectCountFolders() __asm__("FUN_087dba0c");
    virtual CMediaResultSet *selectFoldersInFolder(const int &start, const int &count) __asm__("FUN_087db374");
    virtual int executeCreateTrackTemp() __asm__("FUN_087db6dc");
};

class CPMMEFolderSelectsCDDA : public CPMMEFolderSelectsDMS {
public:
    CPMMEFolderSelectsCDDA();
    virtual ~CPMMEFolderSelectsCDDA();
    virtual int executeCreateTrackTemp() __asm__("FUN_087d5da0");
};

#endif
