#ifndef CPDSYNCTRANSACTIONS_H
#define CPDSYNCTRANSACTIONS_H

#pragma interface

#include "CMediaQuery.h"

enum ETransactionResult {
    TRANSACTION_ABORTED,
    TRANSACTION_SUCCEEDED,
    TRANSACTION_FAILED
};

class CDSyncTransactionObserver {
public:
    virtual void onTransactionBusy(int busy);
};

class CDSyncTransactionHandler {
public:
    virtual void onTransactionFinished(int result);
};

class CPMMEDirectedSyncData;

struct SDSyncQueryHandle {
    void release() __asm__("FUN_087cce88");

    CMediaResultSet *result;
};

class CPDSyncOwner {
public:
    void fixTitle(CHBString &title) __asm__("FUN_087971cc");
};

class CPDSyncTransaction {
public:
    CPDSyncTransaction(CDSyncTransactionHandler *handler);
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
    virtual void vf16();
    virtual CMediaDMSFacade *getFacade();
    virtual void vf18();
    virtual void vf19();
    virtual void finished(int result);

    void setObserver(CDSyncTransactionObserver *observer) __asm__("FUN_087cd058");
    void abort() __asm__("FUN_087cd02e");
    void disconnect() __asm__("FUN_087cd068");
    int isPending() const __asm__("FUN_087937b0");

    CMediaDMSListener *listener() { return (CMediaDMSListener *)this; }

protected:
    int m_4[3];
    SDSyncQueryHandle m_query;
};

class CPDSyncFullNameTr : public CPDSyncTransaction {
public:
    CPDSyncFullNameTr(CDSyncTransactionHandler *handler);
    virtual ~CPDSyncFullNameTr();
    const unsigned long long &getEntryID() const __asm__("FUN_0879392e");
    const CHBString &getFullName() const __asm__("FUN_08793940");
    void start(CMediaDMSFacade *facade) __asm__("FUN_087cd1b0");

private:
    unsigned long long m_entryID;
    CHBString m_fullName;
};

class CPDSyncMetaInfoTr : public CPDSyncTransaction {
public:
    CPDSyncMetaInfoTr(CDSyncTransactionHandler *handler);
    virtual ~CPDSyncMetaInfoTr();
    void setRequest(unsigned long long entryID, CHBString info) __asm__("FUN_087cdc94");
    void start(CMediaDMSFacade *facade) __asm__("FUN_087ce610");

private:
    unsigned long long m_entryID;
    CHBString m_info;
};

class CPDSyncRatingTr : public CPDSyncTransaction {
public:
    CPDSyncRatingTr(CDSyncTransactionHandler *handler);
    virtual ~CPDSyncRatingTr();
    int getEntryID() const __asm__("FUN_08793872");
    int getRating() const __asm__("FUN_08793882");
    void start(CMediaDMSFacade *facade) __asm__("FUN_087cebac");

private:
    unsigned long long m_entryID;
    int m_rating;
};

class CPDSyncTracklistTr : public CPDSyncTransaction {
public:
    CPDSyncTracklistTr(CDSyncTransactionHandler *handler);
    void start(CMediaDMSFacade *facade) __asm__("FUN_087ce718");
    void onExecuted(const int &error, CMediaResultSet *result) __asm__("FUN_087cde18");

private:
    CPDSyncOwner *m_owner;
    unsigned long long m_entryID;
    unsigned long long m_folderID;
    int m_contentType;
    int m_index;
    int m_count;
    CFolderPath m_tracks;
    int m_position;
};

class CPDSyncChangeFolderTr : public CPDSyncTransaction {
public:
    CPDSyncChangeFolderTr(CDSyncTransactionHandler *handler);
    void onExecuted(CMediaResultSet *result, const int &error) __asm__("FUN_087ce948");

private:
    CMediaResultSet *m_fillHandle;
    CMediaResultSet *m_clearHandle;
    CFolderPath m_path;
    int m_count;
};

class CPDSyncPlaybackFolderTr : public CPDSyncTransaction {
public:
    CPDSyncPlaybackFolderTr(CPMMEDirectedSyncData *data, CDSyncTransactionHandler *handler);
    virtual ~CPDSyncPlaybackFolderTr();
    void setRequest(const unsigned long long &entryID, const long long &mediumID) __asm__("FUN_08793a68");
    const unsigned long long &getEntryID() const __asm__("FUN_08793ab4");
    const CFolderPath &getFolderPath() const __asm__("FUN_08793ac6");
    const CHBString &getTitle() const __asm__("FUN_08793ad8");
    const long long &getOffset() const __asm__("FUN_08793aea");
    void start(CMediaDMSFacade *facade) __asm__("FUN_087cf104");
    void vcSelectFolderPath(CMediaResultSet *result) __asm__("FUN_087ce24c");
    void vcSelectTrackParentFolder(CMediaResultSet *result) __asm__("FUN_087cecd8");

private:
    CPDSyncOwner *m_owner;
    unsigned long long m_entryID;
    unsigned long long m_mediumID;
    CFolderPath m_path;
    CHBString m_title;
    long long m_offset;
    int m_selectingParent;
};

void splitDisplayName(const CHBString &name, CHBString &displayName) __asm__("FUN_087970ec");

#endif
