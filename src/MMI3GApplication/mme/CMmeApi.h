#ifndef CMMEAPI_H
#define CMMEAPI_H

#pragma interface

#include "CHBString.h"

struct CMmeSyncStatus {
    unsigned long long m_mediaId;
    unsigned short m_passesDone;
    unsigned short m_currentPass;
    unsigned short m_passesToDo;
    int m_syncId;
    int m_20;
};

struct CMediaCopyStatus {
    unsigned long long m_queueId;
    unsigned long long m_sourceFileId;
    unsigned long long m_destinationFileId;
    int m_units;
    int m_28;
    unsigned long long m_position;
    unsigned long long m_length;
};

int operator!=(const CMediaCopyStatus &a, const CMediaCopyStatus &b) __asm__("FUN_08f9c9c0");

class CMmeApi {
public:
    CMmeApi(const CHBString &path, const CHBString &name, int checkTimeouts, unsigned timeout, unsigned b);
    virtual ~CMmeApi();
    int open(int flags) __asm__("FUN_08f9c418");
    int shutdown() __asm__("FUN_08f9c18c");
    int close() __asm__("FUN_08f95b50");
    int isConnected() const { return m_connected; }

    int setupCharConvert(const CHBString &configuration, int type) __asm__("FUN_08f96224");
    int getLocale(char *locale) __asm__("FUN_08f96340");
    int setLocale(const char *locale) __asm__("FUN_08f9642c");
    int deletePlayList(unsigned long long id) __asm__("FUN_08f96a3c");
    int setPlayListStatement(unsigned long long id, const CHBString &statement) __asm__("FUN_08f96b3c");
    int createPlayList(unsigned long long mediaId, const CHBString &name, unsigned long long &id)
        __asm__("FUN_08f96c50");
    int getMediaCopyStatus(CMediaCopyStatus *status) __asm__("FUN_08f9711c");
    int getSyncStatus(CMmeSyncStatus *entries, unsigned *count) __asm__("FUN_08f97824");
    int syncFile(unsigned long long mediaId, const CHBString &path, unsigned long long fileId, int &syncId)
        __asm__("FUN_08f97970");
    int cancelDirectedSync(int syncId) __asm__("FUN_08f97af0");
    int syncDirected(unsigned long long mediaId, const CHBString &path, int options, int &syncId)
        __asm__("FUN_08f97be0");
    int setPriorityFolder(unsigned long long folderId) __asm__("FUN_08f97d10");
    int cancelSync(unsigned long long mediaId) __asm__("FUN_08f97e10");
    int resyncMediaStore(unsigned long long mediaId, unsigned long long folderId, int options)
        __asm__("FUN_08f97f10");
    int setCppmKey(const void *data, int size) __asm__("FUN_08f98360");
    int setDriveRegion(int region) __asm__("FUN_08f98450");
    int startDeviceDetection() __asm__("FUN_08f9c0ac");

private:
    CHBString m_path;
    CHBString m_name;
    void *m_handle;
    int m_connected;
    char m_20[56];
};

const char *apiResultName(int result) __asm__("FUN_08f95eec");

#endif
