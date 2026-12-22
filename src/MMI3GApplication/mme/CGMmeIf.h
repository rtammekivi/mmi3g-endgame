#ifndef CGMMEIF_H
#define CGMMEIF_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

struct CMediaStoreChange {
    unsigned long long m_fileId;
    unsigned long long m_timestamp;
    int m_addedFiles;
    int m_addedFolders;
    int m_flags;
};

struct CSyncStateEntry {
    unsigned long long m_mediaId;
    int m_passesDone;
    int m_currentPass;
    int m_passesToDo;
    int m_syncId;
};

class CSyncStateList {
public:
    CSyncStateList();
    ~CSyncStateList();
    void append(const CSyncStateEntry &state) __asm__("FUN_083e48c0");
    int count() const { return m_count; }
    const CSyncStateEntry &operator[](int i) const __asm__("FUN_083e6acc");

private:
    int m_count;
    int m_capacity;
    CSyncStateEntry *m_data;
    CSyncStateEntry m_default;
};

class CGMmeGlobalImpl;

class CGMmeIf {
public:
    CGMmeIf(CGMmeGlobalImpl *impl);
    virtual ~CGMmeIf();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void onSyncState(const CSyncStateList &states);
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
    virtual void vf23();
    virtual void onMediaStoreEvent(const int &event, const unsigned long long &mediaId, const int &syncId,
                                   const int &slotType, const int &storageType, const CMediaStoreChange &change);
    virtual void onError(const int &type, const int &reason, const long long &data);
    virtual void vf26();
    virtual void vf27();
    virtual void onSyncFolderData(const int &event, const unsigned long long &mediaId,
                                  const unsigned long long &folderId, const int &pass, const int &files,
                                  const int &folders);

    void resyncMediaStore(const unsigned long long &mediaId, const int &options, const unsigned long long &folderId)
        __asm__("FUN_083e5ac0");
    void createUserPlayList(const CHBString &name, const unsigned long long &mediaId) __asm__("FUN_083e5cac");
    void syncDirected(const unsigned long long &mediaId, const CHBString &path, const int &options)
        __asm__("FUN_083e5de4");
    void shutdown(const int &restart) __asm__("FUN_083e5eb4");
    void syncFile(const unsigned long long &oldFileId, const unsigned long long &mediaId, const CHBString &filename)
        __asm__("FUN_083e5f70");
    void sendError(unsigned id) __asm__("FUN_08464df0");
    void responseCreateUserPlayList(const unsigned long long &playListId) __asm__("FUN_08465168");
    void responseSyncDirected(const int &syncId) __asm__("FUN_083e5fec");
    void responseSyncFile(const int &syncId) __asm__("FUN_083e6044");
    void setReadyState(const int &state) __asm__("FUN_083e609c");
    void setLocale(const CHBString &locale) __asm__("FUN_083e615c");
    void setRegionCode(int region) __asm__("FUN_083e61b4");
    void notifyError(const int &type, const int &reason, const long long &data) __asm__("FUN_083e6208");
    void notifyMediaStoreEvent(const int &event, const unsigned long long &mediaId, const int &syncId,
                               const int &slotType, const int &storageType, const CMediaStoreChange &change)
        __asm__("FUN_083e6298");
    void notifySyncFolderData(const int &event, const unsigned long long &mediaId,
                              const unsigned long long &folderId, const int &pass, const int &files,
                              const int &folders) __asm__("FUN_083e6370");
    void setSyncState(const CSyncStateList &states) __asm__("FUN_083e6b04");

private:
    char m_4[0xb0];
    CGMmeGlobalImpl *m_impl;
};

const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");
const char *mediaStoreEventName(int event) __asm__("FUN_08f75a44");
const char *slotTypeName(int type) __asm__("FUN_08f74c08");
const char *storageTypeName(int type) __asm__("FUN_08f74a20");
const char *syncFolderDataEventName(int event) __asm__("FUN_08f75b14");

#endif
