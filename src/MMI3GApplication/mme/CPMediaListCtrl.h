#ifndef CPMEDIALISTCTRL_H
#define CPMEDIALISTCTRL_H

#pragma interface

#include "CMediaQuery.h"

struct SMedium {
    SMedium();
    SMedium(const SMedium &medium);
    ~SMedium();

    unsigned long long deviceId;
    unsigned long long msid;
    int type;
    CHBString name;
    CHBString path;
    unsigned flags;
    int slot;
    int slotType;
    int fileSystem;
    int instance;
    int access;
    int isPlayable;
};

class CMediumList {
public:
    CMediumList();
    CMediumList(const CMediumList &list);
    ~CMediumList();
    SMedium &operator[](int i) __asm__("FUN_0876e604");
    int size() const { return m_count; }
    void append(const SMedium &medium) __asm__("FUN_0876ffa0");
    void clear() __asm__("FUN_0876f808");

private:
    int m_count;
    int m_4[16];
};

struct SDevice {
    SDevice();
    ~SDevice();

    unsigned long long id;
    unsigned type;
    int m_12;
    int m_16;
    unsigned flags;
    int slot;
};

class CDeviceList {
public:
    void clear() __asm__("FUN_0876fdc0");
    void append(const SDevice &device) __asm__("FUN_0877161c");
    const SDevice &operator[](int i) const __asm__("FUN_0876f13c");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[9];
};

class CHardwareListener {
public:
    CHardwareListener();
    virtual ~CHardwareListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

class CMediastoreListener {
public:
    CMediastoreListener();
    virtual ~CMediastoreListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

class CRipListener {
public:
    CRipListener();
    virtual ~CRipListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

class CPlayerListener {
public:
    CPlayerListener();
    virtual ~CPlayerListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

class CZoneListener {
public:
    CZoneListener();
    virtual ~CZoneListener();
    virtual void onModelChanged();

private:
    int m_4[3];
};

struct SPlayerError {
    int id;
    long long data;
};

struct SPlayerModel {
    void attach(unsigned id, CPlayerListener *listener) __asm__("FUN_08461fe4");
    void detach(CPlayerListener *listener) __asm__("FUN_0846200c");

    char m_0[0x158];
    int playEventState;
    char m_348[0x168 - 0x15c];
    int errorState;
    char m_364[0x184 - 0x16c];
    int errorSource;
    SPlayerError error;
    SPlayerError playEvent;
};

struct SPlayerModelEvent {
    int m_0[7];
    unsigned id;
};

struct SMediastoreSync {
    unsigned long long fileId;
    unsigned long long time;
};

struct SMediastoreModel {
    const int &getSyncState() const { return syncState; }
    const SMediastoreSync &getSync() const { return sync; }
    const int &getErrorType() const { return errorType; }
    const int &getErrorReason() const { return errorReason; }
    const long long &getErrorData() const { return errorData; }
    void attach(unsigned id, CMediastoreListener *listener) __asm__("FUN_08465b40");
    void detach(CMediastoreListener *listener) __asm__("FUN_08465b68");
    const int &getEvent() const { return event; }
    const long long &getEventMsid() const { return eventMsid; }
    const int &getEventSyncId() const { return eventSyncId; }
    const int &getEventState() const { return isEventValid; }
    const int &getAudioState() const { return audioState; }

    char m_0[0x8c];
    int audioState;
    char m_144[0xa8 - 0x90];
    int isAudioStateValid;
    char m_172[0xb4 - 0xac];
    int isSyncStateValid;
    char m_184[0xcc - 0xb8];
    int syncState;
    char m_208[0xe0 - 0xd0];
    int isSyncValid;
    int isEventValid;
    int event;
    long long eventMsid;
    int eventSyncId;
    char m_248[0x100 - 0xf8];
    SMediastoreSync sync;
    char m_272[0x11c - 0x110];
    int errorType;
    int errorReason;
    long long errorData;
};

struct SRipModel {
    void attach(unsigned id, CRipListener *listener) __asm__("FUN_0845be10");
    void detach(CRipListener *listener) __asm__("FUN_0845be24");

    char m_0[0xf8];
    unsigned event;
};

struct SHardwareModel {
    void attach(unsigned id, CHardwareListener *listener) __asm__("FUN_087195f0");
    void detach(CHardwareListener *listener) __asm__("FUN_08719618");
    void request(int nameSpace, long long key) __asm__("FUN_087196d0");
    const int &getNameSpace() const { return nameSpace; }
    const long long &getKey() const { return key; }
    const int &getError() const { return error; }
    const unsigned &getValue() const { return value; }

    char m_0[0x6c];
    int isValueValid;
    char m_112[0x80 - 0x70];
    int isNameSpaceValid;
    int isKeyValid;
    char m_136[0x90 - 0x88];
    int isErrorValid;
    int nameSpace;
    long long key;
    int error;
    unsigned value;
};

struct SZoneModel {
    void attach(unsigned id, CZoneListener *listener) __asm__("FUN_08458f50");
    void detach(CZoneListener *listener) __asm__("FUN_08458f64");
};

class CUsbDetector;

class CPMediaListRequests {
public:
    virtual void requestSlot0();
    virtual void requestSlot1();
    virtual void requestSlot2();
    virtual void requestSlot3();

protected:
    CUsbDetector *m_usbDetector;

private:
    int m_8;
};

class CPMediaListNotifierBase {
public:
    virtual ~CPMediaListNotifierBase();
    virtual void notifierSlot0();
    virtual void notifierSlot1();
    virtual void notifierSlot2();
    virtual void notifierSlot3();
    virtual void notifierSlot4();
    virtual void notifierSlot5();
    virtual void notifierSlot6();
    virtual void notifierSlot7();
    virtual void notifierSlot8();
    virtual void notifierSlot9();
    virtual void notifierSlot10();
    virtual void notifierSlot11();
    virtual void notifierSlot12();
    virtual void notifierSlot13();
    virtual void notifierSlot14();

private:
    int m_4[3];
};

class CPMediaListNotifier : public CPMediaListNotifierBase, public CPMediaListRequests {
public:
    CPMediaListNotifier(const char *name);
    virtual ~CPMediaListNotifier();
    void setNotification(unsigned id, int enable) __asm__("FUN_089bd714");
};

class CPMediaListQueryMap {
public:
    void clear() __asm__("FUN_0876fbb8");

private:
    int m_0[4];
};

class CPlayerErrorListener {
public:
    virtual void onPlayerError();
};

class CPMediaListSyncs {
public:
    CPMediaListSyncs(SMediastoreModel *mediastore);
    ~CPMediaListSyncs();
    void setEnabled(int enabled) __asm__("FUN_087a07d4");
    void setListener(CPlayerErrorListener *listener) __asm__("FUN_0876d4a2");

private:
    int m_0[44];
};

struct SDriveModel;

class CPMediaListActivation {
public:
    virtual void onActivated();
};

class CPMediaListDrive {
public:
    CPMediaListDrive(SDriveModel *drive, int isExternal);
    ~CPMediaListDrive();
    void setListener(CPMediaListActivation *listener) __asm__("FUN_0879d1b4");
    void enable(unsigned id) __asm__("FUN_0879d1c4");
    void disable() __asm__("FUN_0879d20c");

private:
    int m_0[7];
};

class CPMediaListCtrl;

typedef void (CPMediaListCtrl::*MediaQueryHandler)(const int &result, CMediaResultSet *rows);

class CPMediaListQuery {
public:
    CPMediaListQuery(CPMediaListCtrl *owner, int priority);
    ~CPMediaListQuery();
    int select(MediaQueryHandler handler, int medium, int priority, const CHBString &sql, int a, int b, int c, int d,
               const CHBVariant64 *arguments, int e) __asm__("FUN_08771e3c");

private:
    int m_0[13];

public:
    void cancel() __asm__("FUN_087728e4");
    void start() { isEnabled = 1; }
    void stop()
    {
        cancel();
        isEnabled = 0;
    }

    int isEnabled;
};

class CPlaybackDeviceList {
public:
    CPlaybackDeviceList();
    ~CPlaybackDeviceList();

private:
    int m_0[8];
};

class CPMediaListModel {
public:
    CPMediaListModel();
    virtual ~CPMediaListModel();
    virtual void mediaListSlot0();
    virtual void mediaListSlot1();
    virtual void onMediaList(const CMediumList &media);
    virtual void mediaListSlot3();
    virtual void onEnabled(int enabled);
    virtual void mediaListSlot5();
    virtual void mediaListSlot6();
    virtual void mediaListSlot7();
    virtual void mediaListSlot8();
    virtual void mediaListSlot9();
    virtual void mediaListSlot10();
    virtual void mediaListSlot11();
    virtual void mediaListSlot12();
    virtual void mediaListSlot13();
    virtual void mediaListSlot14();
    virtual void mediaListSlot15();
    virtual void mediaListSlot16();
    virtual void mediaListSlot17();
    virtual void mediaListSlot18();
    virtual void mediaListSlot19();
    virtual void mediaListSlot20();
    virtual void mediaListSlot21();
    virtual void mediaListSlot22();
    virtual void mediaListSlot23();
    void notify(unsigned id) __asm__("FUN_0918cf44");
    void setMediaState(int state) __asm__("FUN_0918d134");
    void setEnabled(int enabled) __asm__("FUN_0918d114");
    void setPlaybackDevices(const CPlaybackDeviceList &devices) __asm__("FUN_0918d22c");

protected:
    char m_4[0x6c - 4];
    CMediumList m_media;
    CDeviceList m_devices;
    int m_enabled;
    int m_220;
    CPMediaListQueryMap m_queries;
    char m_240[0x114 - 0xf0];
};

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();

private:
    int m_4[4];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer();

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();

private:
    int m_0[4];
};

class CPMediaListCtrl : public CPMediaListModel,
                        public CHBComponentBase,
                        public CPMediaListActivation,
                        public CPMediaListNotifier,
                        public CHardwareListener,
                        public CHBTimerListener,
                        public CMediastoreListener,
                        public CRipListener,
                        public CPlayerErrorListener,
                        public CPlayerListener,
                        public CZoneListener {
public:
    CPMediaListCtrl();
    virtual ~CPMediaListCtrl();
    void requestSetEnabled(const int &enabled) __asm__("FUN_08772978");
    void onMediastores(const int &result, CMediaResultSet *rows) __asm__("FUN_08770adc");
    void onHardwareModel(const SPlayerModelEvent &event) __asm__("FUN_08771088");
    void onMediastoreModel(const SPlayerModelEvent &event) __asm__("FUN_08772024");
    void onRipModel(const SPlayerModelEvent &event) __asm__("FUN_087721c4");
    void onPlayableFiles(const int &result, CMediaResultSet *rows) __asm__("FUN_08770cb4");
    void onDevices(const int &result, CMediaResultSet *rows) __asm__("FUN_08771638");
    void onPlayerModel(const SPlayerModelEvent &event) __asm__("FUN_08772368");

private:
    void publish(CMediumList &media) __asm__("FUN_08770900");
    void updateDevices(int force) __asm__("FUN_0876ebb4");
    void traceFlags(unsigned flags, unsigned previous, const char *drive) __asm__("FUN_0876d9ac");
    void applyFlags(SMedium &medium, unsigned flags) __asm__("FUN_0876d644");

    enum { USB_COUNT = 6, SLOT_COUNT = 2 };

    void setUsbFlags(unsigned flags)
    {
        for (int i = 0; i < USB_COUNT; i++)
            m_usbFlags[i] = flags;
    }
    void setDriveFlags(unsigned flags) { m_driveFlags = flags; }
    void setAuxFlags(unsigned flags) { m_auxFlags = flags; }
    void setSlotFlags(unsigned flags)
    {
        for (int i = 0; i < SLOT_COUNT; i++)
            m_slotFlags[i] = flags;
    }
    CPMediaListCtrl *self() __asm__("FUN_0876d4c8");
    void updateNames(CMediumList &media) __asm__("FUN_08770284");
    CHBString slotText(int slot) __asm__("FUN_0876d8c8");
    int readMedium(CMediaResultSet *rows, const SDevice &device, const long long &row, SMedium &medium) __asm__("FUN_0876dd54");
    void updateMedium(SMedium &medium, int row, int result) __asm__("FUN_0876d768");
    void copyFlags(CMediumList &media) __asm__("FUN_0876f038");
    void updateSyncs() __asm__("FUN_0876dc08");
    void requestSlots() __asm__("FUN_087722bc");
    void requestMediastores() __asm__("FUN_08771f78");
    void onMediumChanged(const unsigned long long &msid) __asm__("FUN_0876e708");
    void updateAudio(int isFailed) __asm__("FUN_0876ecf4");
    const char *cableCodeText(int code) __asm__("FUN_0876d568");

    CPMediaListQuery m_query;
    SDriveModel *m_internalDrive;
    SDriveModel *m_externalDrive;
    SMediastoreModel *m_mediastore;
    SRipModel *m_rip;
    SPlayerModel *m_player;
    SHardwareModel *m_hardware;
    int m_cableCode;
    int m_isAuxPlugged;
    int m_516;
    CPMediaListDrive m_internalMedia;
    CPMediaListDrive m_externalMedia;
    unsigned m_driveFlags;
    unsigned m_usbFlags[USB_COUNT];
    unsigned m_slotFlags[SLOT_COUNT];
    unsigned m_auxFlags;
    CHBString m_names[USB_COUNT];
    int m_auxAvailable;
    CHBTimer m_timer;
    int m_auxCount;
    CPMediaListSyncs m_syncs;
    int m_isAuxHidden;
    int m_isAudioFailed;
    int m_848;
    int m_852;
    long long m_lastErrorFid;
    int m_driveIndex;
    int m_usbIndex;
    int m_872;
    SZoneModel *m_zone;
};

#endif
