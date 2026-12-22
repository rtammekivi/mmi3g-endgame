#ifndef CPMMEDSYNCLISTHANDLING_H
#define CPMMEDSYNCLISTHANDLING_H

#pragma interface

#include "CHBTrace.h"
#include "CDMSFacade.h"
#include "CPMediaSubCtrl.h"

class CMediaResultSet;

#define LIST_ERROR_FAILED 0x80000000
#define LIST_ERROR_INVALIDATED 0xc0000005

enum ETransactionResult {
    TRANSACTION_ABORTED,
    TRANSACTION_SUCCEEDED,
    TRANSACTION_FAILED
};

struct SDirectedSyncData {
    CPMediaPlayerResponses *getResponses() const { return responses; }

    CPMediaPlayerResponses *responses;
    int controlStatus;
    int m_8[28];
    int active;
};

class CPDSyncTransaction {
public:
    CPDSyncTransaction(int a);
    virtual ~CPDSyncTransaction();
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
    virtual int isBusy();
    void abort() __asm__("FUN_087cd02e");
    int isPending() const __asm__("FUN_087937b0");
    int getResult() const __asm__("FUN_087cd0ec");

private:
    int m_4[2];
    int m_result;
    int m_cookie;
};

class CPDSyncCountEntriesTr : public CPDSyncTransaction {
public:
    CPDSyncCountEntriesTr(int a);
    void setFolderPath(const CPlaylist &path) __asm__("FUN_087cbf50");
    const CPlaylist &getFolderPath() const __asm__("FUN_087cbb70");
    unsigned getCount() const __asm__("FUN_087cbb82");
    int isRunning() const __asm__("FUN_087cda44");
    void start(CDMSFacade *facade) __asm__("FUN_087cd824");

private:
    int m_20[2];
    CPlaylist m_path;
    unsigned m_count;
};

class CPDSyncTracklistTr : public CPDSyncTransaction {
public:
    CPDSyncTracklistTr(int a);
    void setRequest(const long long &entryID, const long long &folderID, const int &contentType, const int &index,
                    const int &count) __asm__("FUN_087cbb94");
    const CPlaylist &getTracks() const __asm__("FUN_087cbbee");
    int getPosition() const __asm__("FUN_087cbc00");
    void start(CDMSFacade *facade) __asm__("FUN_087ce718");

private:
    int m_20[8];
    CPlaylist m_tracks;
    int m_position;
};

class CPDSyncTempTableTr : public CPDSyncTransaction {
public:
    CPDSyncTempTableTr(int a);
    void start(CDMSFacade *facade) __asm__("FUN_087cdaa0");

private:
    int m_create;
};

class CPDSyncTracklistCache {
public:
    void set(const CPlaylist &tracks, const CPlaylist &folderPath) __asm__("FUN_087cbf20");

private:
    int m_0[20];
};

class CPMMEDSyncListHandling {
public:
    CPMMEDSyncListHandling(int a);
    void requestList(const long long &entryID, const int &contentType, const int &index, const int &count) __asm__("FUN_087cbf98");
    void countEntries() __asm__("FUN_087cc190");
    void processPending() __asm__("FUN_087cc30c");
    void finishedTracklistTransaction(int result) __asm__("FUN_087cc400");
    void finishedCountingTransaction(int result) __asm__("FUN_087cc57c");
    void changeFolder(CPlaylist &path) __asm__("FUN_087cc784");
    void reset() __asm__("FUN_087cc8f4");
    void setEnabled(int enabled) __asm__("FUN_087cc974");

private:
    const CPlaylist &folderPath() const { return m_folderPath; }

    int m_0[7];
    CDMSFacade *m_facade;
    SDirectedSyncData *m_data;
    CMediaResultSet *m_libraryNotification;
    CPlaylist m_folderPath;
    CPDSyncCountEntriesTr m_countEntries;
    CPDSyncTracklistTr m_tracklist;
    CPDSyncTempTableTr m_dropTempTable;
    CPDSyncTempTableTr m_createTempTable;
    int m_folderChanged;
    unsigned m_deliveredCount;
    int m_listPending;
    int m_countPending;
    CPDSyncTracklistCache m_cache;
};

#endif
