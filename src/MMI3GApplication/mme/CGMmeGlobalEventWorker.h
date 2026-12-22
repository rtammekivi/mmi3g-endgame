#ifndef CGMMEGLOBALEVENTWORKER_H
#define CGMMEGLOBALEVENTWORKER_H

#pragma interface

#include "CMmeEvent.h"

class CGMmeDevCtrl;

class CGMmeEventThread {
public:
    CGMmeEventThread(const CHBString &path, const CHBString &name, int priority, int isPolling);
    virtual ~CGMmeEventThread();
    void checkResult(int result) __asm__("FUN_08f9560c");

protected:
    char m_4[40];
    CMmeApi m_api;
    CHBString m_name;
    char m_124[12];
};

struct CMmeFileSync {
    unsigned long long m_fileId;
    unsigned long long m_mediaId;
    unsigned long long m_timestamp;
    int m_syncId;
};

struct CMmeStoreSync {
    unsigned long long m_mediaId;
    int m_addedFiles;
    int m_12;
    int m_addedFolders;
    int m_20;
    int m_syncId;
    int m_flags;
    unsigned long long m_timestamp;
};

struct CMmeStoreId {
    unsigned long long m_mediaId;
    int m_syncId;
};

struct CMmeLicensing {
    unsigned long long m_mediaId;
    unsigned long long m_fileId;
};

struct CMmeStateChange {
    unsigned long long m_mediaId;
    int m_oldState;
    int m_newState;
    unsigned short m_slotType;
    unsigned short m_storageType;
};

struct CMmeSyncFailure {
    int m_type;
    int m_4;
    unsigned long long m_mediaId;
    int m_syncId;
    int m_param;
};

struct CMmeGlobalMsg {
    int m_type;
    int m_4;
    union {
        unsigned long long m_data;
        CMmeFileSync m_fileSync;
        CMmeStoreSync m_storeSync;
        CMmeStoreId m_store;
        CMmeLicensing m_licensing;
        CMmeFolderData m_folder;
        CMmeStateChange m_state;
        CMmeSyncFailure m_syncError;
    };
};

class CGMmeGlobalEventWorker : public CGMmeEventThread {
public:
    CGMmeGlobalEventWorker(CGMmeDevCtrl *devCtrl, const CHBString &path);
    virtual ~CGMmeGlobalEventWorker();
    void processEvent(const CMmeGlobalMsg &msg) __asm__("FUN_083e3a54");

private:
    void post(const CMmeEvent &event) __asm__("FUN_083e359c");
    void onCopyEvent(const CMmeGlobalMsg &msg) __asm__("FUN_083e36c0");
    void onSyncError(const CMmeGlobalMsg &msg) __asm__("FUN_083e3724");
    void onCopyError(const CMmeGlobalMsg &msg) __asm__("FUN_083e3780");
    void onFolderEvent(const CMmeGlobalMsg &msg) __asm__("FUN_083e37dc");
    void onStoreEvent(const CMmeGlobalMsg &msg) __asm__("FUN_083e38a0");

    CGMmeDevCtrl *m_devCtrl;
    int m_140;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
};

class CMediaCopyStatusEvent {
public:
    CMediaCopyStatus status() const { return m_status; }
    CMediaCopyStatusEvent(const CMediaCopyStatus &status);
    virtual ~CMediaCopyStatusEvent();
    void post() __asm__("FUN_083e3eac");

private:
    int m_4;
    CMediaCopyStatus m_status;
};

class CMediaCopyStatusMessage {
public:
    virtual ~CMediaCopyStatusMessage();
    const CMediaCopyStatusEvent &event() const { return m_event; }

private:
    int m_4[5];
    CMediaCopyStatusEvent m_event;
};

class CMediaCopyStatusReceiver {
public:
    CMediaCopyStatusReceiver();
    virtual ~CMediaCopyStatusReceiver();
    virtual void onCopyStatus(const CMediaCopyStatusMessage &message);

private:
    int m_4[3];
};

void subscribeCopyStatus(CMediaCopyStatusReceiver *receiver) __asm__("FUN_083d3448");
void unsubscribeCopyStatus(CMediaCopyStatusReceiver *receiver) __asm__("FUN_083d3464");

class CGMmeGlobalPollWorker : public CGMmeEventThread {
public:
    CGMmeGlobalPollWorker(CGMmeDevCtrl *devCtrl, const CHBString &path);
    virtual ~CGMmeGlobalPollWorker();
    int processPolling() __asm__("FUN_083e3ecc");

private:
    CMediaCopyStatus m_lastStatus;
};

#endif
