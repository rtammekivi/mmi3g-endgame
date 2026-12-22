#ifndef CGMMEGLOBALIMPL_H
#define CGMMEGLOBALIMPL_H

#pragma interface

#include "CGMmeIf.h"
#include "CMmeApi.h"
#include "CMmeEvent.h"

class CEncodingList {
public:
    CEncodingList();
    ~CEncodingList();
    CEncodingList &operator=(const CEncodingList &other) __asm__("FUN_080b1208");
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CSyncIdList {
public:
    CSyncIdList();
    ~CSyncIdList();
    void append(const int &syncId) __asm__("FUN_0806bec8");
    int indexOf(const int &syncId) const __asm__("FUN_08073e94");
    void removeItem(const int &syncId) __asm__("FUN_083e46ec");
    void resize(int count, const int &fill) __asm__("FUN_0814b1e0");
    void clear() { resize(0, 0); }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

struct CHBByteBuffer {
    int m_references;
    int m_size;
    const void *m_data;
};

class CHBByteArray {
public:
    CHBByteArray();
    ~CHBByteArray();
    CHBByteArray &operator=(const CHBByteArray &other) __asm__("FUN_08c7a8f0");
    int size() const { return m_buffer->m_size; }
    const void *data() const { return m_buffer->m_data; }

private:
    CHBByteBuffer *m_buffer;
};

class CGMmeDevCtrl;

class CGMmeGlobalImpl {
public:
    CGMmeGlobalImpl(CGMmeDevCtrl *devCtrl, CMmeApi *api);
    virtual ~CGMmeGlobalImpl();

    void initialize() __asm__("FUN_083e4268");
    void deinitialize() __asm__("FUN_083e4276");
    void setReadyState(const int &state) __asm__("FUN_083e4284");
    void onEvent(const CMmeEventMessage &message) __asm__("FUN_083e4984");
    void onConnected(int connected) __asm__("FUN_083e55a8");

    void shutdown(int restart) __asm__("FUN_083e4518");
    void startDeviceDetection() __asm__("FUN_083e4db8");
    void syncFile(const unsigned long long &oldFileId, const unsigned long long &mediaId, const CHBString &filename)
        __asm__("FUN_083e4cb0");
    void cancelDirectedSync(const int &syncId) __asm__("FUN_083e4e54");
    void syncDirected(const unsigned long long &mediaId, const CHBString &path, const int &options)
        __asm__("FUN_083e4f50");
    void deleteUserPlayList(const unsigned long long &playListId) __asm__("FUN_083e5054");
    void setUserPlayListStatement(const unsigned long long &playListId, const CHBString &statement)
        __asm__("FUN_083e5124");
    void createUserPlayList(const CHBString &name, const unsigned long long &mediaId) __asm__("FUN_083e51f8");
    void setCppmKey(const CHBByteArray &key) __asm__("FUN_083e52fc");
    void setRegionCode(int region) __asm__("FUN_083e536c");
    void setLocale(const CHBString &locale) __asm__("FUN_083e53ec");
    void setEncodings(const CEncodingList &forcedEncodings, const CHBString &fallbackEncoding)
        __asm__("FUN_083e5478");
    void cancelSync(const unsigned long long &mediaId) __asm__("FUN_083e5694");
    void resyncMediaStore(const unsigned long long &mediaId, const int &options, const unsigned long long &folderId)
        __asm__("FUN_083e5750");
    void prioritizeFolder(const unsigned long long &folderId) __asm__("FUN_083e581c");

private:
    int mediaStoreEvent(const int &type) __asm__("FUN_083e42b4");
    int syncFolderEvent(const int &type) __asm__("FUN_083e4410");
    void onStateEvent(const CMmeEventMessage &message) __asm__("FUN_083e4334");
    void onSyncError(const CMmeSyncErrorData &error) __asm__("FUN_083e444c");
    void updateSyncStates(const CMmeSyncStatus *entries, unsigned count) __asm__("FUN_083e48dc");
    void handleError(int error, const int &type, const int &reason, const long long &data)
        __asm__("FUN_083e4ba8");
    void updateLocale() __asm__("FUN_083e4c24");

    CGMmeDevCtrl *m_devCtrl;
    CMmeApi *m_api;
    CGMmeIf m_if;
    CEncodingList m_forcedEncodings;
    CHBString m_fallbackEncoding;
    CHBString m_locale;
    int m_regionCode;
    CHBByteArray m_cppmKey;
    CSyncIdList m_syncIds;
};

#endif
