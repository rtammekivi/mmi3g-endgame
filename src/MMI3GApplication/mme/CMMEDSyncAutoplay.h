#ifndef CMMEDSYNCAUTOPLAY_H
#define CMMEDSYNCAUTOPLAY_H

#include "CMediaQuery.h"

class CMMEDSyncAutoplay;

typedef void (CMMEDSyncAutoplay::*AutoplayHandler)(const int &error, CMediaResultSet *result);

class CAutoplayQueries {
public:
    CMediaResultSet *select(AutoplayHandler handler, int priority, int group, const CHBString &sql, int start, int count,
                            int a, int b, const CHBVariant64 *arguments, int c) __asm__("FUN_087d04e4");
    void setMediaPresent(int present) { m_mediaPresent = present; }

private:
    int m_0[13];
    int m_mediaPresent;
};

class CDSyncResponses;

struct CDSyncSourceKey {
    CDSyncSourceKey();
    ~CDSyncSourceKey();

    long long deviceID;
    int mediumID;
};

struct SAutoplayPosition {
    SAutoplayPosition(const SAutoplayPosition &position);
    ~SAutoplayPosition();
    const long long &getDeviceId() const { return deviceId; }
    const long long &getMediumId() const { return mediumId; }
    int isSameMedium(const SAutoplayPosition &position) const
    {
        return mediumId == position.mediumId && deviceId == position.deviceId;
    }
    int getContentFilter() const { return contentFilter; }
    long long deviceId;
    long long mediumId;
    long long time;
    long long entryId;
    long long m_32;
    int m_40;
    int m_44;
    int contentFilter;
    int m_52;
    CHBString fileName;
    CHBString m_60;
    CFolderPath folders;
};

class CPMMEDirectedSyncData {
public:
    void setControlStatus(int state) __asm__("FUN_08796fd8");

    CPMMEDirectedSyncData(CDSyncResponses *responses);
    ~CPMMEDirectedSyncData();
    void setEnabled(int enabled) __asm__("FUN_0879705c");
    void setPosition(const SAutoplayPosition &newPosition, int restore) __asm__("FUN_0879733c");
    CDSyncSourceKey getSource() const __asm__("FUN_0879366c");
    const SAutoplayPosition &getPosition() const { return position; }
    const long long &getDeviceID() const { return position.deviceId; }
    const long long &getMediumID() const { return position.mediumId; }
    long long getActiveMediumID() const { return position.mediumId; }
    int getControlStatus() const { return m_state; }
    int findDeviceType() const __asm__("FUN_08797088");
    int getDeviceType() const { return deviceType; }
    int isEnabled() const { return enabled; }
    int isMediumSet() const { return m_116; }
    int getMediaType() const { return m_mediaType; }
    int isActive() const { return m_116 && enabled; }

    CDSyncResponses *m_responses;
    int m_state;
    SAutoplayPosition position;
    int deviceType;
    int m_116;
    int enabled;
    int m_mediaType;
};

struct SSyncedMedium {
    long long mediumId;
    int flags;
};

class CSyncedMediumList {
public:
    const SSyncedMedium &operator[](int i) const __asm__("FUN_0876f000");
    int size() const { return count; }

    int count;
    int m_4[11];
};

class CMediaSyncManager {
public:
    static CMediaSyncManager *get(const char *name) __asm__("FUN_0918d630");
    void disconnect() __asm__("FUN_0918d65c");
    void requestSyncedMedia(long long deviceId, int a, long long mediumId, int b, const int &c) __asm__("FUN_0918d768");

    const CSyncedMediumList &getMedia() const { return media; }

    int m_0[54];
    CSyncedMediumList media;
    int status;
};

struct SSyncNotification {
    int m_0[7];
    unsigned id;
};

class CAutoplayListener {
public:
    virtual void onAutoplayFolder(int result, const CFolderPath &folders);
};

#define SYNC_NOTIFICATION_MEDIA_SYNCHRONIZED 0xc0000004

enum EAutoplayState {
    AUTOPLAY_IDLE,
    AUTOPLAY_SELECT_ROOT_FOLDER,
    AUTOPLAY_WAIT_FOR_SYNC
};

class CMMEDSyncAutoplay {
public:
    CMMEDSyncAutoplay(CPMMEDirectedSyncData *medium, CMediaSyncManager *syncManager);
    ~CMMEDSyncAutoplay();
    void selectRootFolder() __asm__("FUN_087d0620");
    void continueAutoplay() __asm__("FUN_087d075c");
    void onSyncNotification(const SSyncNotification &notification) __asm__("FUN_087d07a8");
    void notifyFolder() __asm__("FUN_087d0b0c");
    void notifyFailed() __asm__("FUN_087d0b78");
    void vcRootFolder(const int &error, CMediaResultSet *result) __asm__("FUN_087d0bcc");
    void cancel() __asm__("FUN_087d0dc8");
    void vcMedium(const int &error, CMediaResultSet *result) __asm__("FUN_087d0e04");
    void start(CAutoplayListener *listener) __asm__("FUN_087d0f68");

private:
    int m_0[4];
    CMediaSyncManager *m_syncManager;
    CAutoplayListener *m_listener;
    CPMMEDirectedSyncData *m_medium;
    CAutoplayQueries m_queries;
    int m_state;
    CFolderPath m_folders;
    int m_trackCount;
};

#endif
